// How often are pointing pairs / box-line reduction available, and how often are they necessary?
// Run from the repo root:  node tools/research/sudoku/pointing_stats.js
// Hard/Expert: 400 generated puzzles each (seeded, deterministic). Master/Extreme: the offline bank.
const path = require('path'), fs = require('fs'), vm = require('vm');
const c = require('./sudoku-core-instrumented.js');
const bankSrc = fs.readFileSync(path.join(__dirname, '..', '..', '..', 'src', 'games', 'sudoku', 'sudoku-bank.js'), 'utf8');
const sb = { window: {} }; vm.runInNewContext(bankSrc, sb);
const bank = sb.window.SUDOKU_BANK;
const sets = { hard: [], expert: [] };
for (const d of ['hard', 'expert']) {
  for (let s = 1; sets[d].length < 400 && s < 5000; s++) {
    const p = c.generate(d, { seed: 9000 + s * 7, maxAttempts: 60 });
    if (p.level === c.LEVELS[d]) sets[d].push(p.puzzle);
  }
}
for (const d of ['master', 'extreme']) sets[d] = bank[d].map(([p]) => [...p].map(Number));

const names = { 2: 'pair', 3: 'locked', 4: 'triple', 5: 'xwing' };
const only = t => [0, 1, 2, 3, 4, 5].filter(x => x !== t);
const out = {};
for (const d of Object.keys(sets)) {
  const P = sets[d];
  const a = { n: P.length, pair: 0, locked: 0, pointing: 0, boxline: 0, triple: 0, xwing: 0, lockedNoPair: 0, needsLocked: 0 };
  for (const pz of P) {
    // 1) availability at the first stall (after all singles are exhausted)
    const stall = c.rate(pz, 2);
    if (!stall.solved) {
      const avail = {};
      for (const t of [2, 3, 4, 5]) {
        const log = [];
        const r = c.rate(stall.grid, 6, { skip: only(t), log });
        avail[names[t]] = Object.keys(r.steps).length > 0;
        if (t === 3) { avail.pointing = log.includes('P_STEP'); avail.boxline = log.includes('B_STEP'); }
      }
      for (const k of ['pair', 'locked', 'pointing', 'boxline', 'triple', 'xwing']) if (avail[k]) a[k]++;
      if (avail.locked && !avail.pair) a.lockedNoPair++;
    }
    // 2) necessity: can the rest of the toolkit finish the puzzle without locked candidates?
    if (!c.rate(pz, 6, { skip: [3] }).solved) a.needsLocked++;
  }
  out[d] = a;
}
console.log(JSON.stringify(out, null, 1));
