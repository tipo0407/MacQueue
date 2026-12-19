const {strict:assert}=require('node:assert'), fs=require('node:fs'), path=require('path'), cp=require('child_process');
const base=fs.mkdtempSync(path.join(require('os').tmpdir(),'macqueue-test-')), opt={env:{...process.env,HOME:base},encoding:'utf8'}, src=path.resolve(__dirname,'Agent.pl');
const root=base+'/Library/Application Support/MacQueue', ctrl=root+'/control.json', q=root+'/jobs.json';
const j=p=>JSON.parse(fs.readFileSync(p)), write=(p,d)=>{if(p===ctrl&&d.collect===undefined)d.collect=1;fs.mkdirSync(path.dirname(p),{recursive:true});fs.writeFileSync(p,JSON.stringify(d))};
const paths={codex:base+'/.codex/hooks.json',claude:base+'/.claude/settings.json',google:base+'/.gemini/config/hooks.json'};
const old={google:{myhook:{enabled:true}},claude:{env:{MY_ENV:'keep'},hooks:{PreToolUse:[{matcher:'Bash',hooks:[{command:'echo original'}]}]}},codex:{description:'test',hooks:{Stop:[{hooks:[{command:'echo original'}]}]}}};
const cmd=(...args)=>cp.execFileSync('/usr/bin/perl',['-f',src,...args],opt);
const delay=ms=>new Promise(r=>setTimeout(r,ms));
const payload=(p,id,ev,cm='npm run build',name)=>p=='google'?{conversationId:'test',hookEventName:ev,toolCall:{id,name:name||'run_command',args:{CommandLine:cm}},lastUserInput:'秘密'}:{session_id:'test',hook_event_name:ev,tool_name:name||'Bash',tool_input:{command:cm},tool_use_id:id};
const proc=(p,id,ev,cm,name)=>{
 const cfg=j(paths[p]), e=(cfg.hooks||cfg["macqueue-local-v1"])[ev].at(-1).hooks[0].command;
 let child=cp.spawn('/bin/sh',['-c',e],opt);
 let buf='', err=''; child.stdout.on('data',b=>buf+=b);child.stderr.on('data',b=>err+=b); child.stdin.end(JSON.stringify(payload(p,id,ev,cm,name)));
 return new Promise((resolve,reject)=>child.on('close',n=>{if(n!==0||err)reject(new Error([n,buf,err].join(' ')));else resolve(buf)}))
};
const wait=async cond=>{for(let i=0;i<100;i++){try{if(cond())return}catch{}await delay(100)}throw Error('timeout '+fs.readFileSync(q))};
(async()=>{
for(let p of Object.keys(paths)){write(paths[p],old[p]);cmd('attach',p);cmd('attach',p)}
assert.deepEqual(j(root+'/links.json'),{claude:1,codex:1,google:1});
assert.equal(j(paths.claude).hooks.PreToolUse.length,2);
console.log('merge + idempotent OK');
const pulse=setInterval(()=>{let d=new Date();fs.utimesSync(ctrl,d,d)},3000);pulse.unref();
write(ctrl,{pressure:2,slots:1,on:1});
assert.equal(await proc('codex','r','PreToolUse','ls -la'),'');
const singles=['xcodebuild -list','xcodebuild -workspace App -showBuildSettings','docker compose ps','docker inspect test-image','docker logs build-a','npm view test-kit','node --version','node -e "build.js"','pwd','echo "make build"','git status','cat package.json','npm --version','make --help','make -n build','which pytest','python3 -m unittest test_api.py','/bin/python3 -m pytest -q tests/api.py::test_one','pytest tests/api.py','npx jest a.spec.ts','env FOO=/tmp/project vite --help','git commit -m "npm run build"','cat /tmp/pytest'];
for(const cm of singles){let out=await Promise.race([proc('codex','l'+cm,'PreToolUse',cm),delay(2500).then(()=>{throw Error('blocked '+cm)})]);assert.equal(out,'')}
assert.equal(j(q).light,singles.length+1);
console.log(String(singles.length+1)+' light commands bypass yellow OK')
let a=proc('claude','a','PreToolUse');await wait(()=>Object.keys(j(q).wait).length===1);
let b=proc('codex','b','PreToolUse','cargo test');await wait(()=>Object.keys(j(q).wait).length===2);
let c=proc('google','c','PreToolUse','','invoke_subagent');await wait(()=>Object.keys(j(q).wait).length===3);
assert.equal(j(q).started,undefined);
await proc('google','read','PreToolUse','pwd');assert.equal(Object.keys(j(q).wait).length,3)
write(ctrl,{pressure:1,hold:Date.now()/1000+2,slots:1,on:1});
await delay(1350);assert.equal(j(q).started,undefined);
console.log('3 clients waiting at WARN + cool down OK');
assert.equal(await a,'');assert.equal(j(q).last.app,'claude');
await delay(4400);assert.equal(j(q).started,1);
await proc('claude','a','PostToolUseFailure');assert.equal(await b,'');assert.equal(j(q).last.app,'codex');
await proc('codex','b','PostToolUse');assert.equal(await c,'');assert.equal(j(q).last.app,'google');
assert.equal(Object.keys(j(q).run).length,0);console.log('FIFO + release success/failure + auto launch OK');
assert.ok(!/秘密|cargo test|npm run|test/.test(fs.readFileSync(q,'utf8')));
write(ctrl,{pressure:4,on:1});let d=proc('google','d','PreToolUse','npx playwright test');await wait(()=>Object.keys(j(q).wait).length===1);
write(ctrl,{pressure:4,on:0});assert.equal(await d,'');assert.equal(Object.keys(j(q).wait).length,0);console.log('monitor-only releases queue OK');
const many=['npm run dev','pnpm --filter app dev','npm start','node scripts/build.js','docker compose -f local.yml up -d','podman run app','docker run --rm web-image','vite dev','npm run preview','python3 -m http.server','make build','cd app && npm run build','pytest','python3 -m unittest','python3 -m unittest discover','pytest -n 4 tests/a.py','npx playwright test','python3 -m pytest tests/e2e.py','bash -lc "cargo test"','npm test','swift build','docker build .','pnpm run build','xcodebuild test','echo test && pytest','/usr/bin/env A=/tmp/a python3 -m unittest discover'];
write(ctrl,{pressure:4,on:1,slots:1});let jobs=many.map((c,i)=>proc('google','test'+i,'PreToolUse',c));await wait(()=>Object.keys(j(q).wait).length===many.length)
assert.equal(await proc('claude','check','PreToolUse','pytest app_test.py'),'')
assert.equal(Object.keys(j(q).wait).length,many.length)
console.log(String(many.length)+' heavy commands queue while light commands bypass critical OK')
write(ctrl,{pressure:4,on:0});await Promise.all(jobs)
assert.equal(Object.keys(j(q).wait).length,0)
write(ctrl,{pressure:1,slots:1,on:1});let cur=j(q);cur.next=0;cur.ramp=0;write(q,cur)
await proc('google','go','PreToolUse','make build');
assert.equal(Object.keys(j(q).run).length,1)
const next=proc('claude','build','PreToolUse','make build')
await wait(()=>Object.keys(j(q).wait).length===1)
const before=Date.now();await proc('google','go','PostToolUse','make build')
await next; assert.ok(Date.now()-before<2000)
await proc('claude','build','PostToolUse','make build')
assert.equal(Object.keys(j(q).run).length,0)
console.log('Antigravity releases slot directly to Claude OK')
const total=(app,k)=>Object.values(j(q).daily12).reduce((n,d)=>n+(d[app]?.[k]||0),0);
for(const p of Object.keys(paths)){
  assert.equal(total(p,'recovered'),1);
  assert.equal(total(p,'light'),p==='codex'?singles.length+1:1);
  assert.ok(total(p,'waitMs')>0);
  assert.ok(total(p,'returned')>=1);
}
assert.equal(total('claude','failureSignal'),1);
assert.equal(total('google','subagent'),1);
assert.equal(total('google','bypassed'),many.length+1);
write(ctrl,{pressure:1,on:1,slots:1});
await proc('google','service','PreToolUse','npm run dev');
assert.equal(Object.keys(j(q).run).length,0);
assert.equal(total('google','services'),1);
await proc('google','service','PostToolUse','npm run dev');
assert.ok(j(q).next>=Date.now()/1000+5);
const resetService=j(q);resetService.next=0;resetService.ramp=0;write(q,resetService);
console.log('Service startup stagger without reserving a long-lived build slot OK');
write(ctrl,{pressure:1,on:1,collect:0});
const off=j(q).daily12;
await proc('codex','disabled','PreToolUse','pwd');
assert.deepEqual(j(q).daily12,off);
console.log('Per-app daily metrics, privacy, disable recording OK');
const auto=(overrides={})=>write(ctrl,{pressure:1,on:1,slots:2,adaptive:1,measured:Math.floor(Date.now()/1000),budget:1250,headroom:3800,swapMiB:100,costs:{'codex.build':500,'claude.build':500},...overrides});
for(const [which,extras] of [['pair',{}],['stale',{measured:1}],['budget',{budget:850}],['new',{costs:{'codex.build':400}}]]){
  auto(extras);
  await proc('codex',which+'1','PreToolUse','make build');
  const two=proc('claude',which+'2','PreToolUse','make build');
  if(which==='pair'){
    await two;assert.equal(Object.keys(j(q).run).length,2);
  }else{
    await wait(()=>Object.keys(j(q).wait).length===1);await delay(600);
    assert.equal(Object.keys(j(q).run).length,1);
  }
  await proc('codex',which+'1','PostToolUse');await two;
  await proc('claude',which+'2','PostToolUse');
  assert.equal(Object.keys(j(q).run).length,0);
}
assert.equal(j(q).done14.length,8);assert.ok(!/make build|秘密|npm run/.test(JSON.stringify(j(q))));
console.log('Learned pairs, stale samples, budget, unknown class and private completion receipts OK');
auto({joint15:1,cpuHold:1,cpuSingle:1,slots:1});
let hot=proc('google','hot','PreToolUse','make build');
await wait(()=>Object.keys(j(q).wait).length===1);
await proc('claude','light15','PreToolUse','git status');
assert.equal(Object.keys(j(q).run).length,0);
auto({joint15:1,cpuHold:0,cpuSingle:1,pressure:2});
await delay(700);assert.equal(Object.keys(j(q).wait).length,1);
auto({joint15:1,cpuHold:0,cpuSingle:1});
await hot;assert.equal(Object.keys(j(q).run).length,1);
await proc('google','hot','PostToolUse');
assert.equal(total('google','cpuQueued'),1);assert.equal(total('google','cpuResumed'),1);
auto({joint15:1,cpuHold:1,measured:1});await proc('codex','old15','PreToolUse','make build');await proc('codex','old15','PostToolUse');
console.log('Joint gate, CPU wait, memory still high, light bypass, resume, stale CPU signal OK');
for(let p of Object.keys(paths)){cmd('detach',p);assert.deepEqual(j(paths[p]),old[p])}
fs.writeFileSync(paths.google,'broken');let r=cp.spawnSync('/usr/bin/perl',[src,'attach','google'],opt);assert.notEqual(r.status,0);assert.equal(fs.readFileSync(paths.google,'utf8'),'broken');console.log('restore and refuse malformed config OK');
console.log('All passed')
})().catch(e=>{console.error(e);process.exit(1)})
