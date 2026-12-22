# Contest

Đề, lời giải, checker, trình sinh test và bộ test của các kỳ thi.

| Thư mục | Kỳ thi | Bài |
|---|---|---|
| `KSCL_2026_2027_Ngay1` | KSCL HSGQG 2026-2027, ngày thi thứ nhất | SWLIGHTS, HEDGEHOG, AMUSEPARK |
| `KSCL_2026_2027_Ngay2` | KSCL HSGQG 2026-2027, ngày thi thứ hai | SHOESORT, CONFER, MAJVOTE |
| `PreVOI_HTT` | Đề thi thử lần 3 HSG quốc gia 2026-2027 (22/12/2026) | TASK, MAP, DISTANCE |

Mỗi ngày thi có:

- `de/`: đề (PDF và bản Markdown dùng cho trang web);
- `BaiK_<ten>/`: lời giải chính (`<TEN>.cpp`), lời giải trâu (`trau*`), lời giải sai để thử test (`sai*`), checker nếu bài có nhiều đáp án, `gen_tests.py` và thư mục `tests/subK/NN.inp|out`;
- `tools/`: `make_pdf.mjs` in đề ra PDF, `make_sql.py` đưa đề và test lên trang web.

Sinh lại test của một bài: `python3 gen_tests.py tests` trong thư mục của bài, rồi chạy lời giải chính để có file `.out`.
