// LB1 progress site. Draws everything from data.json (tools/progress.py
// --write), except the city, which needs none of it. D3 lays out and zooms the
// two maps and the chart. The map idea is saga's (https://opensaga.dev/progress/).
(async function () {
  "use strict";
  const $ = (s, el = document) => el.querySelector(s);
  const $$ = (s, el = document) => [...el.querySelectorAll(s)];
  const calm = matchMedia("(prefers-reduced-motion: reduce)").matches;
  const num = d3.format(",");
  const hex = a => "0x" + a.toString(16).padStart(8, "0");
  const esc = s => String(s).replace(/[&<>"]/g, c => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" }[c]));
  const css = v => getComputedStyle(document.documentElement).getPropertyValue(v).trim();
  // dates as the visitor's own browser writes them, in their time zone
  const when = (t, opt) => new Date(t * 1000).toLocaleString(undefined, opt);
  const kb = b => b >= 1048576 ? (b / 1048576).toFixed(2) + " MB" : b >= 10240 ? Math.round(b / 1024) + " KB" : num(b) + " B";
  // rounded down, so 100 means nothing is left
  const down = (x, d = 0) => (Math.floor(x * 10 ** d) / 10 ** d).toFixed(d);
  const nav = $(".top nav"), menu = $("#menu");
  const toggleMenu = open => menu.setAttribute("aria-expanded", open);
  menu.onclick = () => toggleMenu(menu.getAttribute("aria-expanded") !== "true");
  document.addEventListener("click", e => { if (e.target !== menu) toggleMenu(false); });
  document.addEventListener("keydown", e => {
    if (e.key === "Escape" && menu.getAttribute("aria-expanded") === "true") {
      toggleMenu(false);
      menu.focus();
    }
  });

  scene(); // now, not after data.json: the city is on screen while that downloads

  let D;
  try {
    const response = await fetch("data.json", { cache: "no-cache" });
    if (!response.ok) throw new Error(response.status);
    D = await response.json();
  } catch {
    $("#gen").textContent = "Could not load progress data. Reload the page to try again.";
    $$(".headline, #stats, #map, #progress, #start, nav a[href='#map'], nav a[href='#progress'], nav a[href='#start']").forEach(el => el.remove());
    return;
  }

  // --- the data ----------------------------------------------------------------
  const GH = "https://github.com/" + (D.repo || "opensagadev/lb1");
  const REF = D.sha || "main";
  const NOTES = "https://github.com/opensagadev/decomp-tools/blob/main/notes/";  // the compiler notes the games share
  const U = D.units || [];
  const unitName = v => v == null ? null : typeof v === "string" ? v : U[v];
  // the area of each unit; a function with no file and no home is in the last one
  const AREA = D.areas || [], unitArea = [];
  AREA.forEach((r, i) => r[7].forEach(u => unitArea[u] = i));
  const F = D.functions.map(r => ({
    a: r[0], s: r[1], st: r[2], name: r[3] || null, file: unitName(r[4]), saga: r[5] || null, how: r[6] || null,
    fz: r[7] != null ? r[7] : null, blk: r[8] || null, home: unitName(r[9]), stale: !!r[10],
    area: unitArea[r[4] != null ? r[4] : r[9]] ?? AREA.length - 1,
  }));
  const byAddr = new Map(F.map(f => [f.a, f]));
  const made = Date.parse(D.generated) / 1000;
  const fnHash = /^#0x[0-9a-f]{4,8}$/i; // a link to one address
  const short = f => f.data ? f.name || f.kind.what : f.name ? f.name.split("(")[0].trim().split(/\s+/).pop().replace(/^[*&]+/, "") : "FUN_" + f.a.toString(16).padStart(8, "0");
  const STATE = { m: "matched", s: "stub", n: "to do, named", u: "to do", l: "library code" };
  const BLK = new Map((D.blockers || []).map(b => [b[0], { label: b[1], card: b[2] }]));
  const pctOf = f => f.st === "m" ? 100 : f.st === "s" ? f.fz : f.st === "l" ? null : 0;

  // every game function belongs to a unit: its file, the file or directory its
  // neighbours are in, or nowhere yet. Library code (the CRT) is in none.
  const units = [], unitBy = new Map(), libs = [], libBy = new Map();
  for (const f of F) {
    if (f.st === "l") continue;
    let key = (f.file || f.home || "unplaced/").replace(/^src\//, "");
    if (key.endsWith("/")) key += "(not placed yet)";
    let u = unitBy.get(key);
    if (!u) {
      const lib = key.split("/")[0];
      let l = libBy.get(lib);
      if (!l) libBy.set(lib, l = { name: lib, units: [], bytes: 0 }), libs.push(l);
      u = { key, lib: l, label: key.slice(lib.length + 1), fns: [], bytes: 0, on: true, guess: !f.file };
      unitBy.set(key, u); units.push(u); l.units.push(u);
    }
    f.u = u; u.fns.push(f); u.bytes += f.s; u.lib.bytes += f.s; u.lib.nf++;
    if (f.file) u.guess = false;
    if (f.st === "m") u.mb += f.s, u.lib.mb += f.s, u.lib.nm++;
    if (f.st === "s") u.sb += f.s, u.lib.sb += f.s;
  }
  // Everything in the exe that is not one of those functions: the strings,
  // constants, tables, library code and so on, as items of the same map.
  const KIND = D.map.kinds.map(([sec, what]) => ({ sec, what, st: what === "static libraries" ? "e" : sec === ".rdata" || sec === ".data" ? "d" : "k" }));
  let end = 0;
  const G = D.map.runs.map(([skip, size, k, ours, name, u]) => {
    const a = end + skip, file = unitName(u);
    end = a + size;
    return { a, s: size, st: KIND[k].st, kind: KIND[k], ours: !!ours, name: name || null, file, u: file ? unitBy.get(file.replace(/^src\//, "")) : undefined, data: true };
  });
  const M = F.concat(G).sort((a, b) => a.a - b.a);
  // The linker lays a file out in one run of addresses (tools/manifest.py fails
  // the build if the matched functions of two files interleave), so they say
  // where it starts and ends. The files that rule exempts (D.split) hold
  // several runs, and their strays do not cut another file's range.
  const split = new Set(D.split);
  const placed = f => f.file && f.st === "m" && !split.has(f.file);
  let prev = null;
  for (const f of F) {
    if (!f.file || f.st !== "m") continue;
    const runs = f.u.runs || (f.u.runs = []);
    if (runs.length && (f.u === prev || !split.has(f.file))) runs[runs.length - 1][1] = f.a + f.s;
    else runs.push([f.a, f.a + f.s]);
    prev = f.u;
  }
  const span = ([lo, hi]) => hex(lo) + "–" + hex(hi);
  const fileName = u => u.key.split("/").pop();
  // where a function goes, by address: its file's range, or the files either side
  function place(f) {
    const own = f.file && f.u.runs && f.u.runs.find(([lo, hi]) => f.a >= lo && f.a < hi);
    if (own) return (f.u.runs.length > 1 ? "one of " + f.u.runs.length + " ranges of its file: " : "file range ") + span(own);
    const i = d3.bisector(g => g.a).left(F, f.a);
    let j = i - 1, k = i + 1;
    while (j >= 0 && !placed(F[j])) j--;
    while (k < F.length && !placed(F[k])) k++;
    const a = F[j], b = F[k];
    if (a && b && a.u === b.u) return "inside the range of " + fileName(a.u) + ": " + span(a.u.runs.find(r => f.a < r[1]));
    return [a && fileName(a.u) + " ends " + hex(a.a + a.s), b && fileName(b.u) + " starts " + hex(b.a)].filter(Boolean).join(", ");
  }
  const last = l => l.name === "unplaced" ? 1 : 0;
  libs.sort((a, b) => last(a) - last(b) || b.bytes - a.bytes);
  for (const l of libs) l.units.sort((a, b) => a.label.localeCompare(b.label));
  const tint = d3.scaleOrdinal(["#4cb2ff", "#ffd500", "#ff7ab6", "#7be0a0", "#c77dff", "#ff9f43", "#8fa3c7"]).domain(libs.map(l => l.name));

  const C = D.counts;
  const done = !C.stub && !C.named && !C.unknown; // the map covers game code only
  const exact = D.exact;
  $("#exact").textContent = down(exact.exact_match_percent, 2) + "%";
  $("#bar").style.width = exact.exact_match_percent + "%";
  $("#bytes").textContent = num(exact.exact_match_bytes) + " of " + num(exact.total_bytes);
  $("#whole").textContent = down(exact.executable_match_percent, 2) + "%";
  $("#functions").textContent = num(exact.exact_functions) + " of " + num(exact.functions);
  $("#gen").innerHTML = `Updated <time datetime="${esc(D.generated)}">${esc(when(made, { dateStyle: "medium", timeStyle: "short" }))}</time>` +
    (D.sha ? ` · <a href="${GH}/commit/${D.sha}">${D.sha.slice(0, 7)}</a>` : "");

  // Night sky and skyline
  function scene() {
    let seed = 2008;
    const rnd = () => ((seed = Math.imul(seed ^ (seed >>> 15), seed | 1), seed ^= seed + Math.imul(seed ^ (seed >>> 7), seed | 61), ((seed ^ (seed >>> 14)) >>> 0) / 4294967296));
    const ri = (lo, hi) => Math.round(lo + rnd() * (hi - lo));

    // the night: more stars the higher you look
    let sky = "";
    for (let i = 0; i < 420; i++) {
      const y = Math.pow(rnd(), 1.5) * 580, big = rnd() < .07;
      sky += `<circle cx="${(rnd() * 1600).toFixed(1)}" cy="${y.toFixed(1)}" r="${(big ? 1.2 + rnd() * .6 : .35 + rnd() * .65).toFixed(2)}" fill-opacity="${((.35 + rnd() * .65) * (1 - y / 660)).toFixed(2)}"/>`;
    }
    $("#sky").innerHTML = sky;

    // the city, three rows deep, standing on y = 360. A third of its windows are lit.
    const rect = (x, y, w, h) => `<rect x="${x}" y="${y}" width="${w}" height="${h}"/>`;
    const path = d => `<path d="${d}"/>`;
    function tower(x, w, h, kind) {
      const y = 360 - h, cx = x + w / 2;
      let s = rect(x, y, w, h);
      if (kind === "step") { // setbacks, then a mast
        let iw = w, iy = y;
        for (let i = 0; i < 3; i++) { iw = Math.round(iw * .68); const ih = ri(10, 26); iy -= ih; s += rect(cx - iw / 2, iy, iw, ih); }
        s += rect(cx - 1, iy - 30, 2, 30);
      } else if (kind === "spire") { // a steep roof between two pinnacles
        const bw = Math.min(w, 26 + ri(0, 14)), rh = Math.round(bw * (1.3 + rnd() * .8)), l = Math.round(cx - bw / 2);
        s += path(`M${l} ${y}L${cx} ${y - rh}L${l + bw} ${y}Z`) + path(`M${x} ${y}v-14l3 -8l3 8v14Z`) + path(`M${x + w} ${y}v-14l-3 -8l-3 8v14Z`) + rect(cx - 1, y - rh - 14, 2, 16);
      } else if (kind === "crown") { // arches narrowing to a needle
        let rr = w / 2, cy = y;
        for (let i = 0; i < 3; i++) { s += path(`M${cx - rr} ${cy}A${rr} ${(rr * 1.3).toFixed(1)} 0 0 1 ${cx + rr} ${cy}Z`); cy = Math.round(cy - rr * .85); rr = Math.round(rr * .62); }
        s += path(`M${cx - 2} ${cy}L${cx} ${cy - 48}L${cx + 2} ${cy}Z`);
      } else if (kind === "tank") { // a water tower on the roof
        const tx = x + ri(5, Math.max(5, w - 24));
        s += rect(x - 2, y - 3, w + 4, 3) + rect(tx, y - 22, 16, 12) + path(`M${tx - 1} ${y - 22}l9 -7l9 7Z`) + rect(tx + 1, y - 10, 2, 8) + rect(tx + 13, y - 10, 2, 8);
      } else { // a parapet, sometimes an aerial
        s += rect(x - 2, y - 3, w + 4, 3);
        if (rnd() < .45) s += rect(x + ri(5, w - 6), y - ri(14, 30), 1.5, 30);
      }
      return s;
    }
    const wins = [];
    function row(kinds, w0, w1, h0, h1, gap, win) {
      let s = "";
      for (let x = -30; x < 1630;) {
        const w = ri(w0, w1), h = ri(h0, h1), kind = kinds[Math.floor(rnd() * kinds.length)], y = 360 - h;
        if (kind !== "lot") { // an empty lot: the row behind shows through
          s += tower(x, w, h, kind);
          if (win) for (let wy = y + 10; wy + win[1] < 354; wy += win[1] + 6)
            for (let wx = x + 7; wx + win[0] <= x + w - 6; wx += win[0] + 5) wins.push([wx, wy, win[0], win[1], win[2]]);
        }
        x += w + (rnd() < gap ? ri(6, 26) : 0);
      }
      return s;
    }
    const far = row(["step", "spire", "crown", "flat", "step"], 34, 74, 150, 300, .5, null);
    const mid = row(["flat", "step", "spire", "tank", "crown", "flat"], 44, 96, 100, 215, .35, [3, 5, " b"]);
    const near = row(["flat", "tank", "flat", "step", "lot", "tank", "spire"], 64, 132, 46, 150, .3, [5, 7, ""]);
    const order = d3.shuffler(rnd)(d3.range(wins.length)), lit = new Set(order.slice(0, Math.round(wins.length / 3)));
    // one path for a row's lit windows and one for its dark ones
    const pane = k => ["", " lit"].map((on, l) => `<path class="win${k}${on}" d="${wins.map((p, i) =>
      p[4] === k && +lit.has(i) === l ? `M${p[0]} ${p[1]}h${p[2]}v${p[3]}h${-p[2]}z` : "").join("")}"/>`).join("");
    const layer = (cls, body) => `<svg class="${cls}" viewBox="0 0 1600 360" preserveAspectRatio="xMidYMax slice">${body}</svg>`;
    $("#skyline").innerHTML =
      layer("far", '<defs><linearGradient id="mist" x1="0" x2="0" y1="0" y2="1"><stop offset="0" stop-opacity="0"/><stop offset="1" stop-opacity=".6"/></linearGradient></defs>' +
        `${far}<rect x="-30" y="150" width="1660" height="210" fill="url(#mist)"/>`) +
      layer("mid", `${mid}${pane(" b")}<rect x="-30" y="230" width="1660" height="130" fill="url(#mist)" opacity=".55"/>`) +
      layer("near", near + pane(""));
  }

  // --- the map ---------------------------------------------------------------------
  const cv = $("#cv"), ctx = cv.getContext("2d"), stage = $("#stage"), tip = $("#tip");
  // the exe map is the file, first byte to last: its sections' bytes laid end to end
  const REG = D.map.sections.map(([, a, size]) => [a, a + size]), BASE = [], KMAX = 500;
  let SPAN = 0;
  for (const [lo, hi] of REG) { BASE.push(SPAN); SPAN += hi - lo; }
  const offOf = a => { let i = REG.length - 1; while (i && a < REG[i][0]) i--; return BASE[i] + a - REG[i][0]; };
  const addrOf = o => { let i = REG.length - 1; while (i && o < BASE[i]) i--; return REG[i][0] + o - BASE[i]; };
  const RAMP = d3.range(101).map(i => d3.interpolateRdYlGn(i / 100));
  const S = { view: "addr", mode: "match", labels: true, blk: null, area: null, hits: null, hover: null, pin: null };
  const T = { addr: d3.zoomIdentity, tree: d3.zoomIdentity };
  let W = 0, H = 0, GUT = 78, rows = 0, BPR = 0, RH = 0, bands = [], leaves = [], groups = [], mapped = false, hatch = null, pal = {};
  const ink = new Map();
  const inkOn = c => {
    if (!ink.has(c)) {
      const { r, g, b } = d3.rgb(c);
      const linear = x => x <= 10 ? x / 3294.6 : ((x / 255 + .055) / 1.055) ** 2.4;
      const luminance = .2126 * linear(r) + .7152 * linear(g) + .0722 * linear(b);
      ink.set(c, luminance > .179 ? "#000" : "#fff");
    }
    return ink.get(c);
  };
  let all = true; // no file is switched off: what is in none shows too
  const lit = f => f.data ? (f.u ? f.u.on : all) && !S.blk && S.area == null && (!S.hits || S.hits.has(f)) : f.st !== "l" && f.u.on && (!S.blk || f.blk === S.blk) && (S.area == null || f.area === S.area) && (!S.hits || S.hits.has(f));

  function palette() {
    pal = { m: css("--good"), s: css("--stub"), n: css("--named"), u: css("--todo"), l: css("--lib"), ours: css("--ours"), d: css("--left"), e: css("--vendor"), k: css("--linker"), accent: css("--accent"), bg: css("--map-bg"), dim: css("--dim") };
    const p = document.createElement("canvas"); p.width = p.height = 8;
    const g = p.getContext("2d");
    g.fillStyle = "#b8860b"; g.fillRect(0, 0, 8, 8); g.strokeStyle = "#5c4300"; g.lineWidth = 2;
    g.beginPath(); g.moveTo(-2, 6); g.lineTo(6, -2); g.moveTo(2, 10); g.lineTo(10, 2); g.stroke();
    hatch = ctx.createPattern(p, "repeat");
  }
  function fill(f) {
    if (f.data) return f.ours ? pal.ours : pal[f.st];
    if (S.mode === "status") return pal[f.st];
    if (f.st === "l") return pal.l;
    if (f.st === "m") return RAMP[100];
    if (f.st === "s") return f.fz == null ? hatch : RAMP[Math.round(f.fz)];
    return RAMP[0];
  }
  const textOn = f => { const c = fill(f); return typeof c === "string" ? inkOn(c) : "#101010"; };

  function layout() {
    const dpr = window.devicePixelRatio || 1;
    W = stage.clientWidth; H = stage.clientHeight;
    GUT = W < 560 ? 68 : 78; // the exe map's gutter: section and library names
    cv.width = W * dpr; cv.height = H * dpr;
    ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
    // exe map: rows of BPR bytes, the whole file on screen at 1x
    rows = Math.max(40, Math.floor(H / 5.2));
    BPR = Math.ceil(SPAN / rows / 256) * 256;
    rows = Math.ceil(SPAN / BPR); RH = H / rows;
    const tally = d3.range(rows).map(() => new Map());
    for (const f of M) { // what most of a row is: a library of the game's code, or a section
      const name = f.data ? f.st === "e" ? "libraries" : f.kind.sec : f.u ? f.u.lib.name : "libraries";
      let off = offOf(f.a), left = f.s;
      while (left > 0) {
        const r = Math.floor(off / BPR), n = Math.min(left, (r + 1) * BPR - off), m = tally[r];
        m.set(name, (m.get(name) || 0) + n); off += n; left -= n;
      }
    }
    bands = [];
    tally.forEach((m, i) => {
      const top = d3.greatest(m, d => d[1]), name = top ? top[0] : null, b = bands[bands.length - 1];
      if (b && (b.name === name || !name)) b.r1 = i; else if (name) bands.push({ name, r0: i, r1: i });
    });
    mapped = false;
    if (S.view === "tree") treemap();
  }

  // function sizes: library > file > function, area = bytes. Built when that view is first shown.
  function treemap() {
    if (mapped) return;
    mapped = true;
    const root = d3.hierarchy({ kids: libs.map(l => ({ lib: l, kids: l.units.map(u => ({ unit: u, kids: u.fns })) })) }, d => d.kids)
      .sum(d => d.kids ? 0 : d.s).sort((a, b) => b.value - a.value);
    d3.treemap().size([W, H]).tile(d3.treemapSquarify.ratio(1.25)).round(false)
      .paddingOuter(d => d.depth === 0 ? 3 : d.depth === 1 ? 2.5 : 0)
      .paddingTop(d => d.depth === 1 ? 17 : 0).paddingInner(d => d.depth === 0 ? 5 : d.depth === 1 ? 1.6 : 0)(root);
    leaves = root.leaves().map(n => ({ f: n.data, x0: n.x0, y0: n.y0, x1: n.x1, y1: n.y1 }));
    for (const n of leaves) n.f.box = n;
    groups = root.descendants().filter(n => n.depth === 1 || n.depth === 2).map(n => ({ lib: n.data.lib, unit: n.data.unit, x0: n.x0, y0: n.y0, x1: n.x1, y1: n.y1 }));
    for (const g of groups) (g.unit || g.lib).box = g;
  }

  // one zoom for both views; each keeps its own transform
  const zoom = d3.zoom().touchable(true).duration(calm ? 0 : 250).scaleExtent([1, KMAX])
    .constrain(t => {
      const left = S.view === "addr" ? GUT : 0, k = t.k;
      return d3.zoomIdentity.translate(Math.min(left * (1 - k), Math.max(W * (1 - k), t.x)), Math.min(0, Math.max(H * (1 - k), t.y))).scale(k);
    })
    // touch: one finger scrolls the page past an unzoomed map; two fingers, or any once zoomed in, are the map's
    .filter(e => (!e.ctrlKey || e.type === "wheel") && !e.button &&
      (e.type !== "wheel" || ((e.deltaY < 0 || T[S.view].k > 1) && performance.now() - scrolled > 350)) &&
      (!e.touches || e.touches.length > 1 || T[S.view].k > 1))
    .on("start", () => stage.classList.add("grab")).on("end", () => stage.classList.remove("grab"))
    .on("zoom", e => { T[S.view] = e.transform; stage.classList.toggle("zoomed", e.transform.k > 1); draw(); });
  let scrolled = 0;
  addEventListener("scroll", () => { scrolled = performance.now(); tip.style.display = "none"; }, { passive: true });
  const sel = d3.select(cv).call(zoom);

  let queued = false;
  function draw() {
    if (queued) return;
    queued = true;
    requestAnimationFrame(() => { queued = false; paint(); });
  }
  function paint() {
    const t = T[S.view];
    ctx.globalAlpha = 1; ctx.fillStyle = pal.bg; ctx.fillRect(0, 0, W, H);
    if (S.view === "addr") paintAddr(t); else paintTree(t);
    hint(t);
  }
  const clip = (s, w, cw) => { const n = Math.floor(w / cw); return n >= s.length ? s : n < 4 ? "" : s.slice(0, n - 1) + "…"; };

  // the screen rectangles of one function on the address map (it may wrap rows)
  function spans(f, t, fn) {
    const k = t.k, rh = RH * k, ppb = (W - GUT) / BPR * k, x0 = GUT * k + t.x;
    let off = offOf(f.a), left = f.s;
    while (left > 0) {
      const r = Math.floor(off / BPR), c = off - r * BPR, n = Math.min(left, BPR - c);
      fn(x0 + c * ppb, t.y + r * rh, n * ppb, rh);
      off += n; left -= n;
    }
  }
  function paintAddr(t) {
    const k = t.k, rh = RH * k, gap = rh > 4 ? Math.min(1.5, rh * .14) : 0;
    const r0 = Math.max(0, Math.floor(-t.y / rh)), r1 = Math.min(rows - 1, Math.floor((H - t.y) / rh));
    const a0 = addrOf(r0 * BPR), a1 = addrOf((r1 + 1) * BPR);
    let i = d3.bisector(f => f.a).left(M, a0);
    if (i > 0 && M[i - 1].a + M[i - 1].s > a0) i--;
    const start = i, names = S.labels && rh >= 13;
    for (; i < M.length && M[i].a < a1; i++) {
      const f = M[i];
      ctx.globalAlpha = lit(f) ? 1 : f.st === "l" ? .5 : .12;
      ctx.fillStyle = fill(f);
      spans(f, t, (x, y, w, h) => { if (x < W && x + w > GUT && y < H && y + h > 0) ctx.fillRect(x, y, Math.max(.7, w - (w > 3 ? 1 : 0)), h - gap); });
    }
    ctx.globalAlpha = 1;
    if (rh >= 7) { // where one file ends and the next begins
      ctx.fillStyle = "#ffffff";
      for (let j = Math.max(1, start); j < i; j++) {
        const f = M[j], p = M[j - 1];
        if (f.u && !f.data && p.u !== f.u) { let once = true; spans(f, t, (x, y, w, h) => { if (once) ctx.fillRect(x - 1.5, y - 1, 2, h - gap + 2); once = false; }); }
      }
    }
    if (names) {
      ctx.textBaseline = "middle"; ctx.textAlign = "left";
      const two = rh >= 30;
      for (let j = start; j < i; j++) {
        const f = M[j];
        if (f.data ? !f.name && f.s < 16 : !lit(f)) continue;
        let once = true;
        spans(f, t, (x, y, w, h) => {
          if (!once || w < 40 || x > W || x + w < GUT) return;
          once = false;
          const xx = Math.max(x, GUT) + 5, ww = x + w - xx - 6;
          ctx.fillStyle = textOn(f);
          ctx.font = "600 11px " + MONO;
          ctx.fillText(clip(short(f), ww, 6.7), xx, y + (h - gap) / 2 - (two ? 7 : 0));
          if (two) {
            ctx.font = "10px " + MONO;
            const p = pctOf(f), where = !f.data && (j === 0 || M[j - 1].u !== f.u) && f.u ? "▸ " + f.u.key.split("/").pop() + " · " : "";
            ctx.fillText(clip(where + num(f.s) + " B" + (f.st === "s" && p != null ? " · " + down(p) + "%" : ""), ww, 6.1), xx, y + (h - gap) / 2 + 8);
            ctx.globalAlpha = 1;
          }
        });
      }
    }
    for (const [f, c, lw] of [[S.pin, pal.accent, 3], [S.hover, "#ffffff", 2]]) {
      if (!f) continue;
      ctx.strokeStyle = c; ctx.lineWidth = lw;
      spans(f, t, (x, y, w, h) => ctx.strokeRect(x - .5, y - .5, Math.max(2, w), Math.max(2, h - gap + 1)));
    }
    const lead = S.hover || S.pin;
    if (lead && !lead.data && lead.u && lead.u.runs) { // the whole range of its file
      ctx.fillStyle = "rgba(255,255,255,.22)";
      for (const [lo, hi] of lead.u.runs) spans({ a: lo, s: offOf(hi - 1) - offOf(lo) + 1 }, t, (x, y, w, h) => { if (y < H && y + h > 0) ctx.fillRect(x, y, w, h - gap); });
    }
    // gutter: the library or section each stretch of rows belongs to
    ctx.fillStyle = pal.bg; ctx.fillRect(0, 0, GUT - 2, H);
    ctx.textAlign = "right"; ctx.textBaseline = "middle"; ctx.font = "700 11px " + MONO;
    for (const b of bands) {
      const y0 = Math.max(0, t.y + b.r0 * rh), y1 = Math.min(H, t.y + (b.r1 + 1) * rh);
      if (y1 <= y0) continue;
      ctx.fillStyle = libBy.has(b.name) ? tint(b.name) : pal.dim; ctx.fillRect(GUT - 8, y0 + 1, 3, Math.max(1, y1 - y0 - 2));
      if (y1 - y0 >= 13) ctx.fillText(clip(b.name, GUT - 16, 6.7), GUT - 13, (y0 + y1) / 2);
    }
  }

  const MONO = css("--mono") || "monospace";
  function paintTree(t) {
    const k = t.k, X = x => x * k + t.x, Y = y => y * k + t.y;
    for (const n of leaves) {
      const x = X(n.x0), y = Y(n.y0), w = (n.x1 - n.x0) * k, h = (n.y1 - n.y0) * k;
      if (x > W || y > H || x + w < 0 || y + h < 0) continue;
      ctx.globalAlpha = lit(n.f) ? 1 : .12;
      ctx.fillStyle = fill(n.f);
      const g = w > 4 && h > 4 ? .8 : 0;
      ctx.fillRect(x, y, Math.max(.6, w - g), Math.max(.6, h - g));
    }
    ctx.globalAlpha = 1;
    if (S.labels) {
      ctx.textBaseline = "middle"; ctx.textAlign = "left";
      for (const n of leaves) {
        const w = (n.x1 - n.x0) * k, h = (n.y1 - n.y0) * k;
        if (w < 52 || h < 13 || !lit(n.f)) continue;
        const x = X(n.x0), y = Y(n.y0);
        if (x > W || y > H || x + w < 0 || y + h < 0) continue;
        ctx.fillStyle = textOn(n.f); ctx.font = "600 11px " + MONO;
        ctx.fillText(clip(short(n.f), w - 9, 6.7), x + 4, y + h / 2 - (h >= 30 ? 6 : 0));
        if (h >= 30) {
          const p = pctOf(n.f);
          ctx.font = "10px " + MONO;
          ctx.fillText(clip(n.f.s + " B" + (n.f.st === "s" && p != null ? " · " + down(p) + "%" : ""), w - 9, 6.1), x + 4, y + h / 2 + 8);
          ctx.globalAlpha = 1;
        }
      }
    }
    // file outlines and names, then the libraries' headers
    for (const g of groups) {
      const x = X(g.x0), y = Y(g.y0), w = (g.x1 - g.x0) * k, h = (g.y1 - g.y0) * k;
      if (x > W || y > H || x + w < 0 || y + h < 0) continue;
      if (g.unit) {
        if (w < 5 || h < 5) continue;
        ctx.strokeStyle = "rgba(0,0,0,.75)"; ctx.lineWidth = Math.min(2.5, 1 + k * .15);
        ctx.strokeRect(x, y, w, h);
        if (S.labels && w >= 74 && h >= 22 && w < W * 1.4) {
          const s = clip(g.unit.label.split("/").pop(), w - 14, 6.2), tw = s.length * 6.2 + 9;
          ctx.fillStyle = "rgba(4,6,12,.82)"; ctx.fillRect(x + 1, y + 1, tw, 15);
          ctx.fillStyle = g.unit.on ? "#fff" : "#fff8"; ctx.font = "10px " + MONO; ctx.textBaseline = "middle"; ctx.textAlign = "left";
          ctx.fillText(s, x + 5, y + 9);
        }
      } else {
        const l = g.lib, head = 17 * k;
        ctx.strokeStyle = tint(l.name); ctx.lineWidth = 1.5; ctx.strokeRect(x, y, w, h);
        ctx.fillStyle = tint(l.name); ctx.font = "700 12px " + MONO; ctx.textBaseline = "middle"; ctx.textAlign = "left";
        const s = l.name + "  " + kb(l.bytes);
        ctx.fillText(clip(s, w - 10, 7.3), Math.max(x, 0) + 6, Math.max(y, 0) + Math.min(head, 17) / 2 + 1);
      }
    }
    for (const [f, c, lw] of [[S.pin, pal.accent, 3], [S.hover, "#ffffff", 2]]) {
      if (!f || !f.box) continue;
      ctx.strokeStyle = c; ctx.lineWidth = lw;
      ctx.strokeRect(X(f.box.x0), Y(f.box.y0), Math.max(2, (f.box.x1 - f.box.x0) * k), Math.max(2, (f.box.y1 - f.box.y0) * k));
    }
  }
  function hint(t) {
    const z = t.k < 10 ? t.k.toFixed(1) : Math.round(t.k);
    if (S.view === "addr") {
      const r = Math.max(0, Math.floor(-t.y / (RH * t.k)));
      $("#hint").textContent = hex(addrOf(r * BPR)) + " at the top · " + (BPR / 1024) + " KiB a row · " + z + "×";
    } else $("#hint").textContent = "area = bytes · grouped by library and file · " + z + "×";
  }

  function at(ev) {
    const r = cv.getBoundingClientRect(), t = T[S.view];
    const px = ev.clientX - r.left, py = ev.clientY - r.top;
    if (S.view === "tree") {
      const x = (px - t.x) / t.k, y = (py - t.y) / t.k;
      for (const n of leaves) if (x >= n.x0 && x < n.x1 && y >= n.y0 && y < n.y1) return n.f;
      return null;
    }
    if (px < GUT) return null;
    const row = Math.floor((py - t.y) / (RH * t.k)), col = (px - t.x - GUT * t.k) / ((W - GUT) / BPR * t.k);
    if (row < 0 || row >= rows || col < 0 || col >= BPR) return null;
    const a = addrOf(row * BPR + col), i = d3.bisector(f => f.a).right(M, a) - 1;
    return i >= 0 && a < M[i].a + M[i].s ? M[i] : null;
  }
  const DATA = { d: "not the original's yet", e: "linked in, not compared yet", k: "not made yet" };
  function describe(f) {
    if (f.data) return f.ours ? "from source" : DATA[f.st];
    const p = pctOf(f);
    return STATE[f.st] + (f.st === "s" ? (p == null ? ", not scored yet" : ", " + p.toFixed(1) + "% alike" + (f.stale ? " (older score)" : "")) : "");
  }
  cv.addEventListener("pointermove", ev => {
    const f = ev.pointerType === "touch" ? null : at(ev);
    if (f !== S.hover) { S.hover = f; draw(); }
    if (!f) { tip.style.display = "none"; return; }
    const where = f.file ? f.file.replace(/^src\//, "") : f.u ? "probably " + f.u.key : "";
    tip.innerHTML = `<b>${esc(f.name || short(f))}</b><span><em>${hex(f.a)}</em> · ${num(f.s)} bytes · <em>${describe(f)}</em></span>` +
      (where ? `<span>${esc(where)}</span>` : "") + (f.data ? `<span>${esc(f.kind.sec + ", " + f.kind.what)}</span>` : f.st !== "l" ? `<span>${esc(place(f))}</span>` : "") +
      (f.blk && BLK.get(f.blk) ? `<span>in the way: <em>${esc(BLK.get(f.blk).label)}</em></span>` : "");
    tip.style.display = "block";
    tip.style.borderLeftColor = f.st === "m" ? pal.m : f.st === "s" ? pal.s : f.data ? fill(f) : f.st === "l" ? pal.dim : RAMP[0];
    const tw = tip.offsetWidth, th = tip.offsetHeight;
    tip.style.left = Math.max(8, Math.min(innerWidth - tw - 8, ev.clientX + 16)) + "px";
    tip.style.top = (ev.clientY + 20 + th > innerHeight ? ev.clientY - th - 12 : ev.clientY + 20) + "px";
  });
  cv.addEventListener("pointerleave", () => { S.hover = null; tip.style.display = "none"; draw(); });
  cv.addEventListener("click", ev => { const f = at(ev); pin(f && f.st !== "l" ? f : null); });

  function pin(f) {
    S.pin = f;
    const el = $("#detail");
    el.classList.toggle("on", !!f);
    draw();
    if (!f) {
      if (fnHash.test(location.hash)) history.replaceState(null, "", location.pathname + location.search);
      return;
    }
    const p = pctOf(f), b = f.blk && BLK.get(f.blk), note = D.notes && D.notes[f.a], addr = hex(f.a);
    history.replaceState(null, "", "#" + addr); // the address bar is the link to what is pinned
    const link = (href, text) => `<a href="${esc(href)}">${text}</a>`;
    const bits = [
      `<span class="tag ${f.data ? f.ours ? "m" : "u" : f.st}">${f.data ? describe(f) : STATE[f.st]}</span>`,
      `<code>${addr}</code>`, num(f.s) + " bytes", esc(f.data ? f.kind.sec + ", " + f.kind.what : place(f)),
      f.st === "s" ? (p == null ? "not scored yet" : p.toFixed(1) + "% alike" + (f.stale ? " (scored before its file last changed)" : "")) : "",
      f.file ? link(`${GH}/blob/${REF}/${f.file}`, esc(f.file)) : f.u ? "no file yet; its neighbours are in <code>" + esc(f.u.key) + "</code>" : "",
      f.saga ? link("https://github.com/opensagadev/saga/blob/main/src/" + f.saga, "saga has a body") : "",
      f.how && f.st !== "m" && !f.data ? "name from: " + esc(f.how) : "",
    ].filter(Boolean);
    el.innerHTML = `<button class="x" type="button" aria-label="Close">×</button><h4>${esc(f.name || short(f))}</h4>` +
      `<div class="meta">${bits.join(" <span>·</span> ")}</div>` +
      (f.st === "s" ? `<div class="note">${b ? "<b>In the way: " + esc(b.label) + ".</b> " : ""}${note ? esc(note) : "Nobody has written down what is in the way yet."} ` +
        (b ? link(NOTES + b.card, "the compiler notes on it") + " · " : "") + (note ? link(`${GH}/blob/${REF}/docs/functions/${addr.slice(2)}.md`, "its note") : "") + "</div>" : "") +
      '<div class="meta">' + (f.data ? "" : `<button class="copy" type="button" data-c="make brief FUNC=${addr}">make brief FUNC=${addr}</button>`) +
      (f.st !== "m" && !f.data ? `<button class="copy" type="button" data-c="make ${f.st === "s" ? "match" : "new"} FUNC=${addr}">make ${f.st === "s" ? "match" : "new"} FUNC=${addr}</button>` : "") +
      `<button class="copy" type="button" data-c="${esc(location.origin + location.pathname)}#${addr}">copy link</button></div>`;
    $(".x", el).onclick = () => pin(null);
    if (f.file) source(f, el);
  }
  // a pinned function's or global's code, fetched from the repository at the commit this page was built from
  const texts = new Map(); // file -> the promise of its text
  const raw = (ref, file) => fetch(`https://raw.githubusercontent.com/${D.repo || "opensagadev/lb1"}/${ref}/${file}`)
    .then(r => r.ok ? r.text() : Promise.reject(new Error(r.status)));
  async function source(f, el) {
    let text = texts.get(f.file);
    if (!text) texts.set(f.file, text = raw(REF, f.file).catch(() => raw("main", f.file)));
    let lines;
    try { lines = (await text).split("\n"); } catch (e) { texts.delete(f.file); return; } // the link to the file is above
    // a function's name is its definition (tools/progress.py), a global's stands in its own. What the compiler wrote has none
    const plain = t => t.replace(/[.*+?^${}()|[\]\\]/g, "\\$&");
    if (!f.name || !f.data && !/[ *&]/.test(f.name.split("(")[0])) return;
    const here = f.data ? new RegExp(`^(?!extern|typedef|#|//)\\w[^(;={]*\\b${plain(f.name.split("::").pop())}\\b[^();]*[;={]`, "m")
      : new RegExp("^[ \\t]*" + f.name.split(" ").map(plain).join("\\s+") + "\\s*[;{]", "gm");
    const text0 = lines.join("\n"), all = f.data ? [here.exec(text0)].filter(Boolean) : [...text0.matchAll(here)];
    const at = all.find(m => m[0].endsWith("{")) || all[0];
    if (!at || S.pin !== f) return;
    let from = text0.slice(0, at.index).split("\n").length - 1;
    // to the brace that closes it (or the ; of a bare declaration), with the comment above it
    let to = from, depth = 0, opened = false;
    while (from > 0 && lines[from - 1].startsWith("//")) from--;
    while (to < lines.length) {
      const code = lines[to++].replace(/"(\\.|[^"\\])*"|'(\\.|[^'\\])*'|\/\/.*/g, "");
      for (const c of code) if (c === "{") { depth++; opened = true; } else if (c === "}") depth--;
      if (opened ? depth <= 0 : (f.data ? /;\s*$/ : /\)\s*(const)?\s*;\s*$/).test(code)) break;
    }
    while (to > from + 1 && !lines[to - 1].trim()) to--;
    $(".src", el)?.remove();
    el.insertAdjacentHTML("beforeend", `<div class="src"><pre><code>${esc(lines.slice(from, to).join("\n"))}</code></pre>` +
      `<a href="${esc(`${GH}/blob/${REF}/${f.file}#L${from + 1}-L${to}`)}">these lines on GitHub ↗</a></div>`);
  }
  document.addEventListener("click", ev => {
    const b = ev.target.closest(".copy");
    if (!b || !navigator.clipboard) return;
    navigator.clipboard.writeText(b.dataset.c).then(() => { b.classList.add("ok"); setTimeout(() => b.classList.remove("ok"), 900); });
  });

  // fly to a rectangle of the current view's unzoomed layout
  function fly(x0, y0, x1, y1, most) {
    const left = S.view === "addr" ? GUT : 0;
    const k = Math.max(1, Math.min(most || KMAX, .88 * Math.min((W - left) / Math.max(1e-6, x1 - x0), H / Math.max(1e-6, y1 - y0))));
    const t = d3.zoomIdentity.translate(left / 2 + W / 2 - k * (x0 + x1) / 2, H / 2 - k * (y0 + y1) / 2).scale(k);
    sel.transition().duration(calm ? 0 : 350).ease(d3.easeCubicInOut).call(zoom.transform, t);
  }
  function flyTo(thing) { // a function, a unit or a library
    if (S.view === "tree") { const b = thing.box; if (b) fly(b.x0, b.y0, b.x1, b.y1, thing.a ? 60 : KMAX); return; }
    const fns = thing.a != null ? [thing] : thing.fns || thing.units.flatMap(u => u.fns);
    if (!fns.length) return;
    const lo = offOf(d3.min(fns, f => f.a)), hi = d3.max(fns, f => offOf(f.a) + f.s);
    const r0 = Math.floor(lo / BPR), r1 = Math.floor((hi - 1) / BPR), px = (W - GUT) / BPR;
    if (thing.a != null && r0 === r1) { const w = Math.max(thing.s * px, 4); fly(GUT + (lo % BPR) * px - w, r0 * RH - RH * 2, GUT + (lo % BPR) * px + 2 * w, (r1 + 1) * RH + RH * 2, 160); } else fly(GUT, r0 * RH, W, (r1 + 1) * RH, 40);
  }

  // --- controls ----------------------------------------------------------------------
  function seg(id, set) {
    const buttons = $$(id + " button");
    for (const b of buttons) {
      b.setAttribute("aria-pressed", b.classList.contains("on"));
      b.onclick = () => {
        if (b.classList.contains("on")) return;
        for (const x of buttons) {
          x.classList.toggle("on", x === b);
          x.setAttribute("aria-pressed", x === b);
        }
        set(b.dataset.v);
        legend(); draw();
      };
    }
  }
  seg("#view", v => {
    S.view = v; S.hover = null;
    if (v === "tree") treemap();
    sel.call(zoom.transform, T[v]);
    search();
  });
  seg("#mode", v => { S.mode = v; });
  $("#labels").onchange = e => { S.labels = e.target.checked; draw(); };
  $("#zi").onclick = () => sel.transition().duration(calm ? 0 : 250).call(zoom.scaleBy, 1.8);
  $("#zo").onclick = () => sel.transition().duration(calm ? 0 : 250).call(zoom.scaleBy, 1 / 1.8);
  $("#zr").onclick = () => sel.transition().duration(calm ? 0 : 350).call(zoom.transform, d3.zoomIdentity);

  const states = new Set(F.map(f => f.st)); // the legend names only what is on the map
  function legend() {
    const k = (c, t) => `<span><i style="background:${c}"></i>${t}</span>`;
    const lib = k(pal.l, "library code, outside the game code count");
    if (S.view === "addr") {
      $("#legend").innerHTML = k(RAMP[100], "code, matched") + (done ? "" : k(RAMP[0], "code, to do")) + k(pal.ours, "data from source") + k(pal.d, "data, not the same yet") +
        k(pal.e, "Microsoft's and NVIDIA's libraries, not compared yet") + k(pal.k, "resources and what the linker makes") + k(pal.bg, "padding");
      return;
    }
    $("#legend").innerHTML = done ? k(RAMP[100], "matched") + lib : S.mode === "match"
      ? `<span>0%<span class="ramp" style="background:linear-gradient(90deg,${d3.range(0, 101, 10).map(i => RAMP[i]).join(",")})"></span>100% identical</span>` +
        (C.stub ? k("repeating-linear-gradient(135deg,#b8860b 0 3px,#5c4300 3px 5px)", "stub, not scored yet") : "") + lib
      : [["m", "matched"], ["s", "stub: written, not exact"], ["n", "to do, has a name"], ["u", "to do"]]
        .filter(([st]) => states.has(st)).map(([st, t]) => k(pal[st], t)).join("") + lib;
  }

  // search: a name, a file or an address
  const q = $("#q");
  function search() {
    const s = q.value.trim().toLowerCase();
    if (!s) { S.hits = null; $("#qn").textContent = ""; draw(); return []; }
    const h = /^(0x)?[0-9a-f]{4,8}$/.test(s) ? s.replace(/^0x/, "").replace(/^0+/, "") : null;
    const hits = (S.view === "tree" ? F : M).filter(f => f.st !== "l" && ((f.name && f.name.toLowerCase().includes(s)) || (f.u && f.u.key.toLowerCase().includes(s)) ||
      (h && f.a.toString(16).startsWith(h))));
    S.hits = new Set(hits);
    $("#qn").textContent = num(hits.length) + " found";
    draw();
    return hits;
  }
  q.addEventListener("input", search);
  q.addEventListener("keydown", e => {
    if (e.key !== "Enter") return;
    const hits = search().filter(f => !f.u || f.u.on);
    if (hits.length) { flyTo(hits[0]); pin(hits[0]); }
  });

  // the file tree
  const files = $("#files");

  const ranges = u => !u.runs ? "" : `<span class="r"${u.runs.length > 1 ? ` title="${u.runs.map(span).join("\n")}"` : ""}>` +
    (u.runs.length > 1 ? u.runs.length + " ranges, " + span([u.runs[0][0], u.runs[u.runs.length - 1][1]]) : span(u.runs[0])) + "</span>";
  files.innerHTML = libs.map((l, i) => `<details open><summary><input type="checkbox" checked data-l="${i}" aria-label="${esc(l.name)}"><span class="n" data-l="${i}" style="color:${tint(l.name)}">${esc(l.name)}</span><span class="p">${kb(l.bytes)}</span></summary>` +
    l.units.map(u => `<label class="f" title="${esc(u.key)}${u.guess ? " (by its neighbours)" : ""}"><input type="checkbox" checked data-u="${units.indexOf(u)}"><span class="n" data-u="${units.indexOf(u)}">${esc(u.label)}</span><span class="p">${kb(u.bytes)}</span>${ranges(u)}</label>`).join("") + "</details>").join("");
  function sync() {
    all = units.every(u => u.on);
    $$("input[data-u]", files).forEach(c => c.checked = units[c.dataset.u].on);
    $$("input[data-l]", files).forEach(c => { const us = libs[c.dataset.l].units, n = us.filter(u => u.on).length; c.checked = n > 0; c.indeterminate = n > 0 && n < us.length; });
    draw();
  }
  files.addEventListener("change", e => {
    const c = e.target;
    if (c.dataset.u) units[c.dataset.u].on = c.checked;
    if (c.dataset.l) libs[c.dataset.l].units.forEach(u => u.on = c.checked);
    sync();
  });
  files.addEventListener("click", e => {
    const n = e.target.closest("span.n");
    if (!n) return;
    e.preventDefault();
    const thing = n.dataset.u ? units[n.dataset.u] : libs[n.dataset.l];
    (thing.units || [thing]).forEach(u => u.on = true);
    sync(); flyTo(thing);
  });
  $("#all").onclick = () => { units.forEach(u => u.on = true); sync(); };
  $("#none").onclick = () => { units.forEach(u => u.on = false); sync(); };
  $("#fq").addEventListener("input", e => {
    const s = e.target.value.trim().toLowerCase();
    $$(".f", files).forEach(el => el.classList.toggle("hide", !!s && !el.title.toLowerCase().includes(s)));
  });
  const toMap = () => $("#map").scrollIntoView(); // from further down the page

  // one filter at a time: the stubs of a blocker, or the functions of an area
  const chip = $("#chip");
  function filter(blk, area) {
    S.blk = blk; S.area = area;
    chip.classList.toggle("on", blk != null || area != null);
    if (blk) $("span", chip).textContent = "stubs: " + BLK.get(blk).label;
    if (area != null) {
      const [name, , nf, nm] = AREA[area];
      $("span", chip).textContent = name + ": " + (nf > nm ? num(nf - nm) + " of " + num(nf) + " functions left" : num(nf) + " functions, all matched");
    }
    $$(".blk").forEach(el => el.classList.toggle("on", el.dataset.b === blk));
    $$("#areas .area").forEach(el => el.classList.toggle("on", +el.dataset.a === area));
    draw();
  }
  $("button", chip).onclick = () => filter(null, null);

  // History tracks matched game code, not exact or whole-file matches.
  function chart() {
    const svg = d3.select("#chart"), w = $("#chart").clientWidth, h = w < 560 ? 220 : 300, m = { t: 16, r: 30, b: 30, l: 48 };
    const hist = D.history.map(r => ({ t: r[0], p: 100 * r[3] / D.total }));
    svg.selectAll("*").remove();
    // one step per sampled commit, not per day: the work came in bursts
    const x = d3.scaleLinear().domain([0, hist.length - 1]).range([m.l, w - m.r]);
    const days = [];
    hist.forEach((d, i) => {
      d.i = i; d.day = when(d.t, { month: "short", day: "numeric" });
      if (!i || d.day !== hist[i - 1].day) days.push(d);
    });
    let edge = -1e9;
    const ticks = days.filter(d => x(d.i) - edge >= 64 && (edge = x(d.i), true));
    const y = d3.scaleLinear().domain([0, 100]).range([h - m.b, m.t]);
    svg.attr("viewBox", `0 0 ${w} ${h}`);
    svg.append("defs").html(`<linearGradient id="fade" x1="0" x2="0" y1="0" y2="1"><stop offset="0" stop-color="${pal.accent}" stop-opacity=".45"/><stop offset="1" stop-color="${pal.accent}" stop-opacity="0"/></linearGradient>`);
    svg.append("g").attr("class", "grid").selectAll("line").data(y.ticks(5)).join("line").attr("x1", m.l).attr("x2", w - m.r).attr("y1", y).attr("y2", y);
    svg.append("g").attr("class", "axis").attr("transform", `translate(0,${h - m.b})`).call(d3.axisBottom(x).tickValues(ticks.map(d => d.i)).tickFormat(i => hist[i].day).tickSizeOuter(0));
    svg.append("g").attr("class", "axis").attr("transform", `translate(${m.l},0)`).call(d3.axisLeft(y).ticks(5).tickFormat(d => d + "%").tickSize(0).tickPadding(8)).select(".domain").remove();
    const X = d => x(d.i);
    svg.append("path").attr("class", "area").attr("d", d3.area().x(X).y0(y(0)).y1(d => y(d.p)).curve(d3.curveStepAfter)(hist));
    svg.append("path").attr("class", "line").attr("d", d3.line().x(X).y(d => y(d.p)).curve(d3.curveStepAfter)(hist));
  }
  // --- areas ---------------------------------------------------------------
  $("#areas").innerHTML = AREA.map(([name, what, nf, nm], i) => nf ?
    `<button class="area" type="button" data-a="${i}"><b>${esc(name)}<small>${esc(what)}</small></b>` +
    `<span>${num(nm)} of ${num(nf)}</span></button>` : "").join("");
  function pickArea(e) {
    const el = e.target.closest(".area");
    if (!el) return;
    const i = +el.dataset.a;
    filter(null, S.area === i ? null : i);
    if (S.area != null) toMap();
  }
  $("#areas").addEventListener("click", pickArea);
  const rel = new Intl.RelativeTimeFormat(undefined, { numeric: "auto" });
  const ago = t => { // as of now, not of the build: the page may have been up for a while
    const h = Math.max(0, (Date.now() / 1000 - t) / 3600);
    return h < 1 ? rel.format(-Math.round(h * 60), "minute") : h < 24 ? rel.format(-Math.round(h), "hour") : h < 24 * 45 ? rel.format(-Math.round(h / 24), "day") : when(t, { month: "short", year: "numeric" });
  };
  $("#recent").innerHTML = (D.changes || []).slice(0, 4).map(([t, sha, pr, who, models, what]) => {
    const [, area, text] = what.match(/^([\w.\/-]+): (.+)$/) || [null, "", what];
    const link = pr ? `<a href="${GH}/pull/${pr}">#${pr}</a>` : `<a href="${GH}/commit/${esc(sha)}">${esc(sha.slice(0, 7))}</a>`;
    return `<div class="rec"><b><time datetime="${new Date(t * 1000).toISOString()}" title="${esc(when(t, { dateStyle: "medium", timeStyle: "short" }))}">${esc(ago(t))}</time></b>` +
      `<div><span>${area ? `<code>${esc(area)}</code> ` : ""}${esc(text)}</span><small>${link} · ${esc(who)}${models.length ? " with " + models.map(esc).join(", ") : ""}</small></div></div>`;
  }).join("") || '<p class="sub">No history in this build.</p>';
  if (D.history.length < 2) $("#chart").parentElement.hidden = true;

  // --- credits: who did it ---------------------------------------------------------------------
  const people = D.people || [], bots = D.machines || [];
  const pay = D.credits || [];
  $("#board").innerHTML = pay.length ? '<h3>Matched functions by pull request author</h3><table class="tbl"><thead><tr><th>Who</th><th>Functions</th><th>Bytes</th><th>AI models</th></tr></thead><tbody>' +
    pay.map(([who, login, n, b, models]) => `<tr><td>${login ? `<a href="https://github.com/${encodeURIComponent(login)}">${esc(who)}</a>` : esc(who)}</td><td>${num(n)}</td><td>${num(b)}</td><td>${models.map(esc).join(", ")}</td></tr>`).join("") +
    '</tbody></table><p class="caption">Only merged work whose functions still match counts, credited to whoever opened the pull request; the models are the ones its commits name in Co-Authored-By or Generated-by lines. Attempts are not counted.</p>' : "";
  const src = D.sources || [];
  if (src.length) $("#board").insertAdjacentHTML("beforeend", '<h3>Upstream sources</h3><table class="tbl"><thead><tr><th>Source</th><th>Functions</th><th>Bytes</th></tr></thead><tbody>' +
    src.map(([name, url, n, b]) => `<tr><td><a href="${esc(url)}">${esc(name)}</a></td><td>${num(n)}</td><td>${num(b)}</td></tr>`).join("") +
    '</tbody></table><p class="caption">The first row counts functions whose pull request says they were ported from saga or saga-pc; the second is libogg and libvorbis, built from the upstream Xiph source. These are also credited to whoever opened the pull request above.</p>');
  $("#crew").innerHTML = (people.length ? '<h3>Contributors</h3><div class="wall">' + people.map(([login, , n]) =>
    `<a class="who" href="https://github.com/${encodeURIComponent(login)}">` +
    `<b>${esc(login)}</b><small>${num(n)} commit${n === 1 ? "" : "s"}</small></a>`).join("") + "</div>" : "") +
    (bots.length ? '<p class="bots"><span>Commits co-written with</span>' + bots.map(([name, n]) => `<i>${esc(name)} <small>${num(n)}</small></i>`).join("") + "</p>" : "");

  // --- stubs: what is in the way ---------------------------------------------------------------
  if (C.stub) {
    const tally = d3.rollups(F.filter(f => f.st === "s"), v => ({ n: v.length, b: d3.sum(v, f => f.s) }), f => f.blk || "none").sort((a, b) => b[1].n - a[1].n);
    const most = d3.max(tally, d => d[1].n) || 1;
    $("#stubsub").innerHTML = `<b>${num(C.stub)}</b> ${C.stub === 1 ? "function is" : "functions are"} written but not byte-identical yet. ${C.stub === 1 ? "Its note" : "Their notes"} in <a href="${GH}/tree/${REF}/docs/functions">docs/functions</a> ${C.stub === 1 ? "says" : "say"} what is in the way, and this counts them. Work a habit out once, write it up in the <a href="${NOTES}README.md">compiler notes</a>, and the stubs in its row are worth another try. Click a row to see its stubs on the map.`;
    $("#blks").innerHTML = tally.map(([code, v]) => {
      const b = BLK.get(code) || { label: code, card: "README.md" };
      return `<div class="blk" data-b="${esc(code)}"><div><b>${esc(b.label)}</b><small><a href="${NOTES}${b.card}">${esc(b.card)}</a></small></div>` +
        `<div class="barw"><u style="width:${100 * v.n / most}%"></u></div><div class="n">${num(v.n)} <small>${kb(v.b)}</small></div></div>`;
    }).join("");
    $("#blks").addEventListener("click", e => {
      const el = e.target.closest(".blk");
      if (!el || e.target.closest("a")) return;
      filter(S.blk === el.dataset.b ? null : el.dataset.b, null);
      if (S.blk) toMap();
    });
  }
  // --- start here ---------------------------------------------------------------------------------
  $("#next").innerHTML = (D.next || []).map(([a, effort, why]) => {
    const f = byAddr.get(a);
    return f ? `<div class="next"><span class="tag ${esc(effort)}">${esc(effort)}</span><div><b title="${esc(f.name || "")}"><a href="#${hex(a)}">${esc(short(f))}</a></b><small>${hex(a)} · ${num(f.s)} bytes · ${esc(why)}</small></div>` +
      `<button class="copy" type="button" data-c="make ${f.st === "s" ? "match" : "new"} FUNC=${hex(a)}">make ${f.st === "s" ? "match" : "new"} FUNC=${hex(a)}</button></div>` : "";
  }).join("") || '<p class="sub">Nothing is ready right now.</p>';

  // Nothing left to match: what asks for matches gives way to what asks for cleanup (#560).
  if (C.stub) $$("#stubs, nav a[href='#stubs']").forEach(el => el.hidden = false);
  else $$("[data-stubs]").forEach(el => el.remove());
  $$(done ? "[data-done]" : "[data-open]").forEach(el => el.hidden = false);
  if (done) $("#mode").remove(); // match % and status colour a finished map the same

  const spy = new IntersectionObserver(es => es.forEach(e => {
    if (e.isIntersecting) $$("a", nav).forEach(a => {
      const on = a.getAttribute("href") === "#" + e.target.id;
      a.classList.toggle("on", on);
    });
  }), { rootMargin: "-45% 0px -50% 0px" });
  $$("main section").forEach(s => spy.observe(s));

  function resize() {
    layout();
    T.addr = T.tree = d3.zoomIdentity;
    sel.call(zoom.transform, d3.zoomIdentity);
    if (D.history.length >= 2) chart();
    paint();
  }
  palette(); legend(); resize();
  let timer;
  new ResizeObserver(() => {
    clearTimeout(timer);
    if (stage.clientWidth && (stage.clientWidth !== W || stage.clientHeight !== H)) timer = setTimeout(resize, 120);
  }).observe(stage);
  // lb1.dev/#exe, which the README links to, is the map of the exe;
  // lb1.dev/#0x006dc2d0 is what is at that address, pinned on it
  function fromHash() {
    if (location.hash === "#exe") { $('#view [data-v="addr"]').click(); toMap(); return; }
    if (!fnHash.test(location.hash)) return;
    const a = parseInt(location.hash.slice(1), 16), f = M.findLast(f => a >= f.a && a < f.a + f.s);
    if (!f || f.st === "l") return;
    if (f.data) $('#view [data-v="addr"]').click();
    filter(null, null);
    if (f.u) f.u.on = true;
    sync();
    flyTo(f); pin(f);
    $("#detail").scrollIntoView({ block: "center" }); // the code arrives under it, the map stays above
  }
  addEventListener("hashchange", fromHash); fromHash();
  // a section link jumped before the lists above it were filled: jump again
  if (/^#[a-z]+$/.test(location.hash) && location.hash !== "#exe") $(location.hash)?.scrollIntoView({ behavior: "instant" });
  // a link to the function already in the address bar changes no hash
  document.addEventListener("click", e => {
    const a = e.target.closest('a[href^="#0x"]');
    if (a && a.hash === location.hash) { e.preventDefault(); fromHash(); }
  });
})();
