'use strict';
const fs=require('node:fs'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const home=fs.mkdtempSync(path.join(require('node:os').tmpdir(),'mq-bridge-'));
const base=home+'/Library/Application Support/MacQueue/',env={HOME:home,PATH:'/usr/bin:/bin'};
fs.mkdirSync(base,{recursive:true});
const ctl={on:1,slots:1,adapters40:[],links:{codex:1},collect:1,pressure:1,cpuPct:10,joint15:true,wait16:true};
function publish(k={}){Object.assign(ctl,k);fs.writeFileSync(base+'temp',JSON.stringify({...ctl,measured:Date.now()/1000-.1}));fs.renameSync(base+'temp',base+'control.json')}
const heartbeat=setInterval(publish,300);heartbeat.unref();
const jobs=()=>JSON.parse(fs.readFileSync(base+'jobs.json'));
const delay=ms=>new Promise(r=>setTimeout(r,ms));
async function until(f){for(let i=0;i<120;i++){if(f())return;await delay(50)}throw Error("Condition not met")}
function send(body,id="demo",native=false){
  return new Promise((resolve,reject)=>{
    const p=cp.execFile('/usr/bin/perl',['-f',path.join(__dirname,'Agent.pl'),native?'hook':'bridge',id],{env,timeout:18000},
        (err,out,msg)=>err||msg?reject(err||new Error(msg)):resolve(native?out:JSON.parse(out).decision));
    p.stdin.end(JSON.stringify(body));
  });
}
const before=(call,work="heavy",options={})=>send({v:1,event:'before',work,call,...options});
const after=call=>send({v:1,event:'after',call});
const native=pre=>send({hook_event_name:pre?'PreToolUse':'PostToolUse',session_id:'xx',tool_use_id:'q',tool_name:'Bash',tool_input:{command:'make build'}},'codex',true);
const waiting=()=>Object.keys(jobs().wait).length;
(async()=>{
  publish();
  assert.equal(await before('private-id'),'bypass');
  publish({adapters40:['demo']});
  assert.equal(await before('private-id','heavy',{cmd:'echo ignored'}),'error');
  assert.equal(await send({v:1,event:'before',work:'light',call:'xy'},'codex'),'error');
  assert.equal(await before('private-id'),'pass');
  assert.equal(await before('private-id'),'deny');
  let n=native(true);await until(()=>waiting()===1);
  await after('private-id');assert.equal(await n,'');
  let b=before('second');await until(()=>waiting()===1);
  await native(false);assert.equal(await b,'pass');
  publish({adapters40:[]});assert.equal(await after('second'),'closed');
  assert.equal(Object.keys(jobs().run).length,0);
  publish({adapters40:['demo'],guardHold40:1});
  n=native(true);await until(()=>waiting()===1);
  b=before('third');await until(()=>waiting()===2);
  assert.equal(await before('quick','light'),'pass');
  await delay(500);assert.equal(waiting(),2);
  publish({guardHold40:0,pressure:2});await delay(700);assert.equal(waiting(),2);
  publish({pressure:1});assert.equal(await n,'');assert.equal(waiting(),1);
  await native(false);assert.equal(await b,'pass');await after('third');
  publish({cpuHold:true});assert.equal(await before('expired','heavy',{maxWait:1}),'deny');
  assert.equal(waiting(),0);publish({cpuHold:false,pressure:2});
  b=before('removed');await until(()=>waiting()===1);publish({adapters40:[]});
  assert.equal(await b,'bypass');assert.equal(waiting(),0);
  const d=Object.values(jobs().daily12);
  assert(d.some(row=>row.community.expiredMs40>=1000));
  assert(!/private-id|demo|expired"|removed/.test(JSON.stringify(jobs()).replaceAll('"expired"','"timeout"')));
  console.log('PASS opt-in, strict schema, duplicate, cross-client FIFO, light bypass, focus/memory recovery, timeout and disconnect');
})().catch(e=>{console.error(e);process.exitCode=1});
