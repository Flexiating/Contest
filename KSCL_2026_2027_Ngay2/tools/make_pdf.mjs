// Dung de thi KSCL HSGQG 2026-2027 ngay 2 thanh PDF.
// Chay: KATEX_DIR=<thu muc node_modules/katex> node tools/make_pdf.mjs <file .html ra>
// roi in bang Chrome:  chrome --headless --no-pdf-header-footer --print-to-pdf=<file .pdf> <file .html>
import { readFileSync, writeFileSync, readdirSync } from 'node:fs';
import { createRequire } from 'node:module';
import path from 'node:path';

const KATEX_DIR = process.env.KATEX_DIR;
const katex = createRequire(path.join(KATEX_DIR, 'package.json'))(KATEX_DIR);
const ROOT = path.resolve(path.dirname(new URL(import.meta.url).pathname), '..');
const BAI = ['Bai4_shoesort', 'Bai5_confer', 'Bai6_majvote'];
const FIRST = 4; // cau dau tien cua ngay 2 la Cau 4

const esc = (s) => s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/"/g, '&quot;');
const tex = (t, display) => katex.renderToString(t, { displayMode: display, throwOnError: true, strict: 'error', output: 'html' });

function inline(text) {
  let out = '', last = 0;
  for (const m of text.matchAll(/`([^`]+)`|\*\*([^*]+)\*\*|\$([^$\n]+)\$/g)) {
    out += esc(text.slice(last, m.index));
    if (m[1] !== undefined) out += `<code>${esc(m[1])}</code>`;
    else if (m[2] !== undefined) out += `<b>${inline(m[2])}</b>`;
    else out += tex(m[3], false);
    last = m.index + m[0].length;
  }
  return out + esc(text.slice(last));
}
function cells(line) {
  const t = line.trim().replace(/^\|/, '').replace(/\|$/, '');
  const out = []; let cur = '', q = null;
  for (const ch of t) {
    if (ch === '$' || ch === '`') q = q === ch ? null : q ?? ch;
    if (ch === '|' && !q) { out.push(cur.trim()); cur = ''; } else cur += ch;
  }
  return [...out, cur.trim()];
}
// Cung tap Markdown voi trang web (src/components/play/Markdown.tsx).
function md(src) {
  const L = src.replace(/\r\n?/g, '\n').split('\n'); let i = 0, h = '';
  const isList = (l) => /^\s*([-*]|\d+[.)])\s+/.test(l);
  const isSep = (l) => /^\s*\|?\s*:?-+:?\s*(\|\s*:?-+:?\s*)*\|?\s*$/.test(l ?? '');
  while (i < L.length) {
    const l = L[i];
    if (!l.trim()) { i++; continue; }
    if (l.trim().startsWith('$$')) {
      let body = l.trim().slice(2);
      if (body.trimEnd().endsWith('$$')) { h += tex(body.trimEnd().slice(0, -2), true); i++; continue; }
      const parts = body.trim() ? [body] : []; i++;
      while (i < L.length && !L[i].trimEnd().endsWith('$$')) parts.push(L[i++]);
      if (i < L.length) { parts.push(L[i].trimEnd().slice(0, -2)); i++; }
      h += tex(parts.join('\n'), true); continue;
    }
    const hd = /^#{2,4}\s+(.*)$/.exec(l);
    if (hd) { h += `<h3>${inline(hd[1])}</h3>`; i++; continue; }
    if (l.includes('|') && isSep(L[i + 1])) {
      const head = cells(l); i += 2; const rows = [];
      while (i < L.length && L[i].includes('|') && L[i].trim()) rows.push(cells(L[i++]));
      h += `<table class="grid"><thead><tr>${head.map((c) => `<th>${inline(c)}</th>`).join('')}</tr></thead><tbody>${rows.map((r) => `<tr>${r.map((c) => `<td>${inline(c)}</td>`).join('')}</tr>`).join('')}</tbody></table>`;
      continue;
    }
    if (isList(l)) {
      const ordered = /^\s*\d/.test(l); const items = [];
      while (i < L.length && L[i].trim()) { if (isList(L[i])) items.push(L[i].replace(/^\s*([-*]|\d+[.)])\s+/, '')); else items[items.length - 1] += ' ' + L[i].trim(); i++; }
      h += `<${ordered ? 'ol' : 'ul'}>${items.map((x) => `<li>${inline(x)}</li>`).join('')}</${ordered ? 'ol' : 'ul'}>`;
      continue;
    }
    const para = [];
    while (i < L.length && L[i].trim() && !L[i].trim().startsWith('$$') && !/^#{2,4}\s/.test(L[i]) && !isList(L[i]) && !(L[i].includes('|') && isSep(L[i + 1]))) para.push(L[i++]);
    h += `<p>${para.map(inline).join('<br>')}</p>`;
  }
  return h;
}

const testFile = (b, n, ext) => {
  for (const d of readdirSync(path.join(ROOT, b, 'tests'))) {
    try { return readFileSync(path.join(ROOT, b, 'tests', d, `${String(n).padStart(2, '0')}.${ext}`), 'utf8'); } catch { /* next */ }
  }
  throw new Error(`missing test ${b} ${n}`);
};

// Hinh truc thoi gian: cac doan [l, r] cua bo du lieu thu `set` trong test; doan thuoc `bold` ve net dam dut.
function timeline(inp, fig) {
  const tok = inp.trim().split(/\s+/).map(Number); let p = 1; let sets = [];
  for (let t = 0; t < tok[0]; t++) { const n = tok[p++]; const v = []; for (let i = 0; i < n; i++) { v.push([tok[p], tok[p + 1]]); p += 2; } sets.push(v); }
  const v = sets[(fig.set ?? 1) - 1];
  const lo = Math.min(...v.map((x) => x[0])) - 1, hi = Math.max(...v.map((x) => x[1])) + 1;
  const W = 400, left = 34, unit = (W - left - 10) / (hi - lo), row = 15, H = fig.ids.length * row + 34;
  const X = (x) => left + (x - lo) * unit;
  let g = '';
  fig.ids.forEach((id, k) => {
    const [l, r] = v[id - 1], y = 12 + k * row, b = fig.bold.includes(id);
    g += `<text x="${left - 8}" y="${y + 4}" text-anchor="end" font-size="10">${id}</text>`;
    g += `<line x1="${X(l)}" y1="${y}" x2="${X(r)}" y2="${y}" stroke="#000" stroke-width="${b ? 3 : 1.2}"${b ? ' stroke-dasharray="6 3"' : ''}/>`;
    g += `<line x1="${X(l)}" y1="${y - 4}" x2="${X(l)}" y2="${y + 4}" stroke="#000" stroke-width="1"/><line x1="${X(r)}" y1="${y - 4}" x2="${X(r)}" y2="${y + 4}" stroke="#000" stroke-width="1"/>`;
  });
  const ay = fig.ids.length * row + 12;
  g += `<line x1="${left}" y1="${ay}" x2="${W - 6}" y2="${ay}" stroke="#000" stroke-width="0.8"/>`;
  for (let x = lo + 1; x < hi; x++) g += `<line x1="${X(x)}" y1="${ay - 2}" x2="${X(x)}" y2="${ay + 2}" stroke="#000" stroke-width="0.6"/><text x="${X(x)}" y="${ay + 13}" text-anchor="middle" font-size="9">${x}</text>`;
  return `<figure class="tl"><svg viewBox="0 0 ${W} ${H}" width="${W * 0.75}pt" height="${H * 0.75}pt" font-family="Times New Roman">${g}</svg><figcaption>${esc(fig.caption)}</figcaption></figure>`;
}

const metas = BAI.map((b) => JSON.parse(readFileSync(path.join(ROOT, 'de', b, 'meta.json'), 'utf8')));
const pts = (m) => m.points.reduce((a, b) => a + b, 0).toLocaleString('vi-VN');
const sec = (title, body) => `<h2>${title}</h2>${body}`;

let pages = `
<section class="cover">
  <div class="center head">
    <b>KỲ THI KSCL HSGQG NĂM 2026-2027</b><br>
    <b>Ngày thi thứ hai</b><br>
    Môn: <b>TIN HỌC</b><br>
    Thời gian: <b>180 phút</b> (không kể thời gian giao đề)<br>
    <span class="small">(Đề thi có ${BAI.length} câu)</span>
  </div>
  <h1>TỔNG QUAN ĐỀ THI</h1>
  <table class="grid overview"><thead><tr><th></th><th>Tên bài</th><th>File chương trình</th><th>File dữ liệu vào</th><th>File kết quả</th><th>Điểm</th></tr></thead><tbody>
  ${metas.map((m, k) => `<tr><td>Bài ${k + FIRST}</td><td>${esc(m.title)}</td><td><code>${m.code}.*</code></td><td><code>${m.code}.INP</code></td><td><code>${m.code}.OUT</code></td><td>${pts(m)}</td></tr>`).join('')}
  </tbody></table>
  <p>Dấu <code>*</code> được thay thế bởi <code>CPP</code> hoặc <code>PY</code> tuỳ theo ngôn ngữ lập trình sử dụng là C/C++ hoặc Python.</p>
  <p class="center"><b>Lập chương trình giải các bài toán sau.</b></p>
</section>`;

BAI.forEach((b, k) => {
  const d = path.join(ROOT, 'de', b); const m = metas[k];
  const read = (f) => readFileSync(path.join(d, f), 'utf8');
  const samples = JSON.parse(read('samples.json'));
  const ex = samples.map((s, j) => `
    <div class="sample"><p class="label">Ví dụ ${j + 1}</p>
    <table class="grid io"><thead><tr><th>Dữ liệu vào</th><th>Kết quả</th></tr></thead>
    <tbody><tr><td><pre>${esc(testFile(b, s.test, 'inp').trimEnd())}</pre></td><td><pre>${esc(testFile(b, s.test, 'out').trimEnd())}</pre></td></tr></tbody></table>
    <div class="explain"><i>Giải thích:</i> ${md(s.explanation)}</div>
    ${s.figures ? `<div class="figs">${s.figures.map((f) => timeline(testFile(b, s.test, 'inp'), f)).join('')}</div><p class="small">Mỗi đoạn là một sự kiện $[l_i, r_i]$ (số bên trái là chỉ số); các đoạn nét đậm đứt là một tập tương thích lớn nhất.</p>`.replace(/\$([^$]+)\$/g, (_, t) => tex(t, false)) : ''}</div>`).join('');
  pages += `
<section class="problem">
  <h1>Câu ${k + FIRST}. ${esc(m.title)} [${m.code}] <span class="pts">(${pts(m)} điểm)</span></h1>
  ${md(read('body.md'))}
  ${sec(`Dữ liệu vào: từ tệp <code>${m.code}.INP</code>`, md(read('input.md')))}
  ${sec(`Kết quả: ghi ra tệp <code>${m.code}.OUT</code>`, md(read('output.md')))}
  ${sec('Ví dụ', ex)}
  <div class="keep">${md(read('notes.md').replace('### Subtask', '## Ràng buộc và subtask')
    .replace(/\n*Dữ liệu vào đọc từ thiết bị vào chuẩn, kết quả ghi ra thiết bị ra chuẩn\.\s*$/, ''))}</div>
</section>`;
});
pages += `
<div class="end center"><p><b>— HẾT —</b></p>
<p><i>Thí sinh KHÔNG được sử dụng tài liệu. Giám thị KHÔNG giải thích gì thêm.</i></p></div>`;

const css = `
@page { size: A4; margin: 18mm 18mm 20mm; @bottom-center { content: "Trang " counter(page) "/" counter(pages); font: 10pt "Times New Roman", serif; } }
body { font: 12pt/1.45 "Times New Roman", Times, serif; color: #000; }
h1 { font-size: 15pt; text-align: center; margin: 0 0 4pt; }
h2 { font-size: 13pt; margin: 14pt 0 4pt; }
h2, h3 { break-after: avoid; }
h3 { font-size: 13pt; margin: 14pt 0 4pt; }
.keep { break-inside: avoid; }
p { margin: 4pt 0; text-align: justify; }
ul, ol { margin: 4pt 0; padding-left: 20pt; } li { margin: 2pt 0; }
code { font-family: "Courier New", monospace; font-size: 11pt; }
pre { font: 11pt/1.3 "Courier New", monospace; margin: 0; white-space: pre-wrap; }
table.grid { border-collapse: collapse; width: 100%; margin: 6pt 0; page-break-inside: avoid; }
table.grid th, table.grid td { border: 0.75pt solid #000; padding: 3pt 6pt; vertical-align: top; text-align: left; }
table.grid th { background: #eee; }
table.io td { width: 50%; }
table.head { width: 100%; text-align: center; margin-bottom: 10pt; } table.head td { width: 50%; vertical-align: top; }
.overview td, .overview th { text-align: center; white-space: nowrap; padding: 3pt 4pt; }
table.grid:not(.io):not(.overview) td:nth-child(-n+2), table.grid:not(.io):not(.overview) th:nth-child(-n+2) { white-space: nowrap; width: 1%; }
.center { text-align: center; } .small { font-size: 11pt; }
.cover p { margin: 6pt 0; }
.problem { page-break-before: always; }
.head { margin-bottom: 14pt; line-height: 1.6; } .end { margin-top: 18pt; break-inside: avoid; } .end p { text-align: center; }
.pts { font-weight: normal; font-size: 13pt; }
.sample { margin-bottom: 8pt; } .sample > table, .sample > .label { break-inside: avoid; break-after: avoid; } .label { font-weight: bold; margin-bottom: 0; }
.explain p, .explain ul { margin: 2pt 0; } .explain ul { padding-left: 18pt; }
.katex { font-size: 1.05em; }
.figs { display: grid; grid-template-columns: 1fr 1fr; gap: 6pt 14pt; margin-top: 6pt; } figure.tl { margin: 0; break-inside: avoid; } figure.tl figcaption { font-size: 10.5pt; text-align: center; }
`;
writeFileSync(process.argv[2], `<!DOCTYPE html><html lang="vi"><head><meta charset="utf-8"><title>KSCL HSGQG 2026-2027 - Ngày thi thứ hai</title>
<link rel="stylesheet" href="file://${KATEX_DIR}/dist/katex.min.css"><style>${css}</style></head><body>${pages}</body></html>`);
console.log('wrote', process.argv[2]);
