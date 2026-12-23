# MacQueue 4.1 Public Beta · Build 29

Use an ordinary macOS account with Apple Command Line Tools. Node.js is used by the scheduling tests. The app itself is native and uses the system Perl interpreter for its hooks.

- Run `zsh test.zsh` for per-role trends and safeguards, classification, admission, resource accounting, persistence, mock Drive and local Git, long waits and queue recovery. The long-wait checks use an accelerated clock.
- Run `zsh test-recovery.zsh` to observe two temporary child processes for a little over one minute. The test checks both identities, requests SIGTERM only for the quiet fixture and leaves the one holding a socket to exit by itself. Run this test separately when there is time to let both children finish.
- Run `zsh build.sh` to build the universal app in `build/`. Run `zsh package.zsh` for the local beta installer in `dist/`. The test signing identity is ad hoc.

## 4.1 modules

- Review40.h stores only allowlisted numeric replay and outcome data under the user's support folder. Workspace40.h hosts five native views. Timeline40.h draws the pressure strip and CPU line.
- Setup41.h adds the setup and health page. Health41.h checks installed hooks, callback freshness and the previous local exit. HealthTests.m covers the interrupted-exit marker, malformed profiles, three hook formats, memory recommendations and short background wake patterns. It runs under test.zsh.
- Policy40.h handles foreground categories and profile choices. Learning.h adjusts the local penalty and known pair budgets. Agent.pl checks active reservations under the jobs lock. See [the adapter protocol](ADAPTERS.md) for the external entry point.
- ReviewTests.m covers matched windows, replay continuity, redaction, policy and learning. BridgeTests.cjs covers the real Perl entry point, disconnection and mixed native queues. Both are included in test.zsh. For release checks run all four focused test scripts. Keep the test Mac awake during test-restart.zsh. A sampling gap over ten seconds invalidates the observation.
- Package with zsh package.zsh. The local ad hoc app seal has no publisher identity. The installer is not Developer ID signed or notarized. No Apple account is needed.

## Public Beta 4.1

- The app requires macOS 13 or newer. Build with current Apple Command Line Tools. The application uses native frameworks and the system Perl. The tests also use Node.js and Python 3.
- Run `zsh test.zsh` to include offline update tests. Run `zsh test-mode21.zsh` and `zsh test-predict30.zsh` for isolated task fixtures. `zsh test-restart.zsh` opens a disposable test app. No cloud accounts or private credentials are needed for these tests.
- The public update file is SHA256SUMS.txt at the root of main. Use one line from `shasum -a 256` for the current installer. Increase the numeric version for each new release. The checker rejects extra lines, redirects and unrecognized filenames. It never executes downloaded data or installs anything. The live network test is opt-in. Compile UpdateTests.m with the same flags as test.zsh and run the result with `--live`.
- Fresh profiles do not enroll in reporting. Git backup requires a pre-existing paired key and an enabled private profile. A 1.3 device with only a repository string cannot fetch a migration profile without an independently established local pin. Previously paired 3.1 profiles do not need migration.
- Keep the bundled HTML and repository policy documents in sync. Settings → About uses local files. The public feedback links use fixed template names. Do not attach diagnostics.
- For official distribution, use Developer ID Application and Developer ID Installer identities with their matching private keys in the login keychain. Authenticate notarytool locally. Set MQ_APP_IDENTITY, MQ_INSTALLER_IDENTITY and MQ_NOTARY_PROFILE in your own environment, then run `zsh package.zsh notarize`. Keep credentials, certificates and profiles outside this tree. A local beta package is ad hoc and unnotarized.

## Resource data

The in-memory snapshot contains local process names, PIDs and identities. History receives only a numeric subset from the scanner. Each five-minute bin may have a `groups17` dictionary. Numeric category IDs index the stable English array in `Groups17.h`. Keep IDs append-only. No dynamic keys are admitted. Existing reports without this field remain readable.

| Field | Meaning |
|---|---|
| m / q | Peak physical footprint in MiB, with RSS fallback / peak during pressure with no managed build |
| c / u | Peak whole-machine CPU share in tenths of a percent / same when under pressure with no managed build |
| sum / t | Sum of sampled MiB / samples while present |
| hs / ht | Same sum / count during pressure with no managed build |
| n / f / busy | Peak process count / peak RSS fallback count / peak count of sustained high-use processes |

`quietHotSec` measures the overlap of no running managed builds with memory warning, critical pressure or a fresh CPU hold. A service can keep running after its launch. Report values are sampled estimates. The scanner cannot prove why a process was started or whether it is still needed. Only the live local inspector can request an exit.


## 1.8 process roles and trends

Role statistics are another view of a subset of the processes in `groups17`. Never add these two views. Numeric keys 0 to 44 in `roles18` encode app index times 15 plus role index. App order is Antigravity, Codex, Claude. Within each app, role order follows `Roles18.h`. Anonymous helpers can perform more than one function. The numeric fields are allowlisted on both import and export. `last18` holds the latest observation time `at` and the sample's aggregate counts `i`, `l`, and `e`.

| Field | Meaning in roles18 |
|---|---|
| s, t | Sum of sampled role footprint in MiB and sample count while present |
| hs, ht | Sum and count during pressure without a managed build |
| m, one, r | Peak group footprint, largest individual footprint and peak group resident size in MiB |
| c, n, f | Peak whole-machine CPU share in tenths of a percent, process count, RSS fallback count |
| i, im, is | Peak low-activity count, their peak aggregate MiB, longest continuous quiet duration in seconds |
| l, d, e | Peak count with sustained growth, largest positive ten-minute change in MiB and peak locally eligible count |

Each process retains only ten completed one-minute low-water marks and the current observation. Losing continuity resets the window. `TrendTests.m` exercises thresholds with a simulated clock. Eligibility is independent of the trend and requires the original detached-tool checks, current local evidence and user confirmation. A role ID or report can never be used as a signal target.

Run `zsh test-recovery.zsh` separately from usage analysis. The two fixture tools appear temporarily as detached test processes under Codex. This check does not target any unrelated executable. Access to language server executable paths is used only to match the known Antigravity application bundle on this Mac. Paths are discarded.

## 2.0

Run the full suite on a Mac. The tests need access to local process ancestry. Run zsh test-restart.zsh to launch a disposable menu app, send local fixture callbacks through its descendant process, refuse stale or busy requests, request a normal exit and verify the new process and before/after measurements. This target uses the distinct bundle ID local.macqueue.test.restart19b. Do not define MQ_FIXTURE19 or MQ_TEST for production builds.

The per-role fields a / as count high-footprint processes and peak duration. health19 captures the latest aggregate reading. restart19 contains a numeric before/after pair when a relaunch completes. The two system counters can change for unrelated reasons. The app never consumes report data to authorize a restart. Session digests are scoped to one launch and never synced.

## Task evidence in 2.1

The local hook file task cache is tasks20.json, with a per-launch scope and a sequence shared by the three runtimes. Sampling requires a fresh controller, task tracking, a connected provider, recognized client ancestry, a session and a tool ID. Only the matching session, runtime PID and token can complete a pair. The app treats process matching as advisory. No task match authorizes a restart, process exit or scheduling override.

Run TaskTests.m via test.zsh for repeated PIDs, simultaneous candidates, prior workers, late descendants, stale evidence and the outbound allowlist. For a client check use the installed app with the local switches enabled and a new conversation. Compare an independent PID or known script and call timing to the Tasks table. Codes in Summary20.h are append-only. App IDs 0, 1 and 2 are Antigravity, Codex and Claude. Call numbers are aliases. A return does not certify success. Missing data does not certify idle.

## Independent controls

In control.json, on is admission, track21 is the callback cache and monitor21 is the full inventory. collect governs history and learning. Missing track21 falls back to 2.0 behavior. New reports add three numeric flags under tasks20, including schedule21 for admission. Connection code 9 means tracking off. Code 1 remains a legacy status. Each window keeps its last status and independent peak values. Re-enabling task tracking starts a new scope. Scheduling changes preserve it.

With Resources off, TaskTree21.h traverses bounded descendants of verified same-user clients via PROC_PPID_ONLY. Full inventories, app RSS, growth tracking and orphan review are skipped. If Scheduling is on, CPU and pressure inputs remain available for admission. Review-assisted restart still requires all three controls, a fresh idle check and explicit confirmation.

Run `zsh test-mode21.zsh` on macOS to exercise an isolated Antigravity-format test client and a Python worker under a temporary home. It checks pairing, matched memory, the absence of a managed job and exclusion of full-monitor fields. This harness requires no account and sends no messages.


## Prediction checks in 3.1

Run `zsh test-predict30.zsh` as a standard user. This uses a fresh temporary home and a protocol fixture. Each of four sequential Python workers allocates 392 MiB. The test exits with code 77 if pressure or headroom is unsuitable. The isolated budget is 200 MiB. Only fixture data goes to the controller. Run `zsh test.zsh` and `zsh test-mode21.zsh` for compatibility.

## 3.1 evaluation

QualityTests.m covers daily persistence, deduplication, exclusion rules, thresholds, mode splits and baseline resets. GitTests verifies both output allowlists. test-predict30.zsh exercises real allocations using an isolated Antigravity client fixture. audit31 contains daily counters by mode and application. googlePy is a subset of google. Sum across days, never across copies of a day from different transports. baseline31 is a per-application rollup inside each five-minute bin. Its peak is the maximum five-minute floor observed in the bin. Older snapshots may retain local task aliases. Both current transports strip tasks20.top before upload.

## What's new in 3.1

Open **Tasks & resources → Tasks → Accuracy** for today's results. The **7-day report** separates Shadow Mode from Scheduling and shows daily counts and seven-day totals. Antigravity Python is a subset of Antigravity. Each eligible completion counts once, even across repeated scans. Counters start when you upgrade. Existing prediction history carries over.

**Coverage** is the share of valid observations that already had a forecast when the call arrived. A task is heavy at 384 MiB or more, before any safety margin. The false positive rate counts light tasks forecast as heavy among predicted tasks that measured light. The false negative rate counts the reverse among predicted tasks that measured heavy. **Heavy caught** includes all measured heavy tasks in its denominator, including those with no forecast. The report also separates peaks of 4 GiB or more and shows how many predictions reached that size. Short, failed, ambiguous and RSS-only calls are excluded. A dash means no denominator. Results apply to sampled calls only.

**Inside apps** separates app components from Python and other workers. The five-minute floor is the lowest observed combined physical footprint of core components, including renderers and language servers. The leading role is included in that total. A high floor starts at one eighth of RAM, bounded to 1–4 GiB (2 GiB on a 16 GiB Mac). Gaps over ten seconds or incomplete readings restart the window. Check idle workspaces if the floor stays high with light workers. This diagnostic cannot establish a leak or safely reclaimable memory. It never closes processes.

