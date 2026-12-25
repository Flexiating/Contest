// Dung de thi PREVOI LQL ngay 5 thanh PDF.
// Chay: KATEX_DIR=<thu muc node_modules/katex> node tools/make_pdf.mjs <file .html ra>
// roi in bang Chrome:  chrome --headless --no-pdf-header-footer --print-to-pdf=<file .pdf> <file .html>
import { readFileSync, writeFileSync, readdirSync } from 'node:fs';
import { createRequire } from 'node:module';
import path from 'node:path';
import { markdown } from './markdown.mjs';

const KATEX_DIR = process.env.KATEX_DIR;
const katex = createRequire(path.join(KATEX_DIR, 'package.json'))(KATEX_DIR);
const ROOT = path.resolve(path.dirname(new URL(import.meta.url).pathname), '..');
const BAI = ['Bai1_streetfood', 'Bai2_drone', 'Bai3_isasignal'];
const FIRST = 1;

const { esc, md } = markdown(katex);

const testFile = (b, n, ext) => {
  for (const d of readdirSync(path.join(ROOT, b, 'tests'))) {
    try { return readFileSync(path.join(ROOT, b, 'tests', d, `${String(n).padStart(2, '0')}.${ext}`), 'utf8'); } catch { /* next */ }
  }
  throw new Error(`missing test ${b} ${n}`);
};

const metas = BAI.map((b) => JSON.parse(readFileSync(path.join(ROOT, 'de', b, 'meta.json'), 'utf8')));
const pts = (m) => m.points.reduce((a, b) => a + b, 0).toLocaleString('vi-VN');
const sec = (title, body) => `<h2>${title}</h2>${body}`;

let pages = `
<section class="cover">
  <div class="center head">
    <b>PREVOI LQL</b><br>
    <b>Ngày thi thứ năm</b><br>
    Môn: <b>TIN HỌC</b><br>
    <span class="small">(Đề thi có ${BAI.length} bài)</span>
  </div>
  <h1>TỔNG QUAN ĐỀ THI</h1>
  <table class="grid overview"><thead><tr><th></th><th>Tên bài</th><th>File chương trình</th><th>File dữ liệu</th><th>File kết quả</th><th>Thời gian</th><th>Bộ nhớ</th><th>Điểm</th></tr></thead><tbody>
  ${metas.map((m, k) => `<tr><td>Bài ${k + FIRST}</td><td>${esc(m.title)}</td><td><code>${m.code}.*</code></td><td><code>${m.code}.INP</code></td><td><code>${m.code}.OUT</code></td><td>${m.time_limit_ms / 1000} giây</td><td>${m.memory_limit_mb / 1024} GB</td><td>${pts(m)}</td></tr>`).join('')}
  </tbody></table>
  <p><i>Ghi chú:</i> Dấu <code>*</code> được thay bằng phần mở rộng tương ứng với ngôn ngữ lập trình. Trên trang web Minhfxb CP, bài làm đọc từ bàn phím và in ra màn hình, không dùng file.</p>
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
    <div class="explain"><i>Giải thích:</i> ${md(s.explanation)}</div></div>`).join('');
  pages += `
<section class="problem">
  <h1>Bài ${k + FIRST}. ${esc(m.title)} [${m.code}] <span class="pts">(${pts(m)} điểm)</span></h1>
  ${md(read('body.md'))}
  ${sec(`Dữ liệu vào: từ tệp <code>${m.code}.INP</code>`, md(read('input.md')))}
  ${sec(`Kết quả: ghi ra tệp <code>${m.code}.OUT</code>`, md(read('output.md')))}
  ${sec('Ví dụ', ex)}
  <div class="keep">${md(read('notes.md').replace('### Subtask', '## Ràng buộc và subtask')
    .replace(/\n*Dữ liệu vào đọc từ thiết bị vào chuẩn, kết quả ghi ra thiết bị ra chuẩn\.\s*$/, ''))}</div>
</section>`;
});
pages += `
<div class="end center"><p><b>— HẾT —</b></p></div>`;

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
writeFileSync(process.argv[2], `<!DOCTYPE html><html lang="vi"><head><meta charset="utf-8"><title>PREVOI LQL ngày 5</title>
<link rel="stylesheet" href="file://${KATEX_DIR}/dist/katex.min.css"><style>${css}</style></head><body>${pages}</body></html>`);
console.log('wrote', process.argv[2]);
