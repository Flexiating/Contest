"""Sinh SQL đưa đề HSG tỉnh lên trang web (chưa có test, chưa bật chấm).

Chạy: python3 -I tools/make_sql.py <thư mục đề>... > ra.sql
Ví dụ: python3 -I tools/make_sql.py HaNoi/2026_2027_BangA HaNoi/2025_2026_BangA > ra.sql

Chạy lại được: bài đã có thì chỉ cập nhật đề, không đụng tới test và công tắc chấm.
"""
import json
import pathlib
import sys

SITE = "https://staging.minhfxb-cp.pages.dev"
NOTE = ("Đề viết lại để luyện tập, không phải nguyên văn đề của Sở. "
        "Lời giải đã đối chiếu với lời giải trâu trên test nhỏ ngẫu nhiên.")


def q(value):
    """Chuỗi SQL; None thành null."""
    if value is None:
        return "null"
    return "'" + str(value).replace("'", "''") + "'"


def problem_sql(paper, folder):
    meta = json.loads((folder / "meta.json").read_text())
    samples = json.loads((folder / "samples.json").read_text())
    text = {name: (folder / f"{name}.md").read_text().strip() for name in ("body", "input", "output", "notes")}

    return f"""
insert into public.problems (slug, title, source_id, contest_id, contest_problem_label, source_problem_id, original_url,
    time_limit_ms, memory_limit_mb, constraints, statement_language, visibility_status, verification_status, verification_notes)
  values ({q(meta['slug'])}, {q(meta['title'])}, v_src, v_contest, {q(meta['label'])}, {q(meta['slug'])}, {q(SITE + '/problems/' + meta['slug'])},
    {meta['time_limit_ms']}, {meta['memory_limit_mb']}, {q(json.dumps(meta['constraints'], ensure_ascii=False))}::jsonb, 'vi', 'published', 'source_reported', {q(NOTE)})
  on conflict (slug) do update set title = excluded.title
  returning id into v_p;
insert into public.problem_statements (problem_id, language, body_md, input_md, output_md, notes_md, samples, content_origin, verification_status, verification_notes, reviewed_at)
  values (v_p, 'vi', {q(text['body'])}, {q(text['input'])}, {q(text['output'])}, {q(text['notes'])},
    {q(json.dumps(samples, ensure_ascii=False))}::jsonb, 'original_rewrite', 'verified', {q(NOTE)}, now())
  on conflict (problem_id, language) do update set body_md = excluded.body_md, input_md = excluded.input_md,
    output_md = excluded.output_md, notes_md = excluded.notes_md, samples = excluded.samples;
insert into public.problem_judge (problem_id, enabled, checker) values (v_p, false, {q(meta['checker'])})
  on conflict (problem_id) do nothing;"""


def paper_sql(folder):
    paper = json.loads((folder / "de" / "de.json").read_text())
    problems = sorted(p for p in (folder / "de").iterdir() if p.is_dir())

    return f"""
insert into public.contests (source_id, slug, name, year, round, scope, is_official, start_date)
  values (v_src, {q(paper['slug'])}, {q(paper['name'])}, {paper['year']}, {q(paper['round'])}, 'provincial', true, {q(paper['date'])})
  on conflict (source_id, slug) do update set name = excluded.name
  returning id into v_contest;""" + "".join(problem_sql(paper, p) for p in problems)


print(f"""do $nap$
declare v_src uuid; v_contest uuid; v_p uuid;
begin
insert into public.problem_sources (slug, name, source_type, country, attribution_requirements, redistribution_policy, notes)
  values ('hsg-tinh', 'Đề thi học sinh giỏi cấp tỉnh môn Tin học', 'official_provincial', 'VN',
    'Đề do các Sở Giáo dục và Đào tạo tổ chức. Đề đăng trên trang là bản viết lại để luyện tập, không phải nguyên văn.', 'links_only', 'Mỗi đề là một dòng trong bảng contests.')
  on conflict (slug) do nothing;
select id into strict v_src from public.problem_sources where slug = 'hsg-tinh';"""
      + "".join(paper_sql(pathlib.Path(a)) for a in sys.argv[1:])
      + "\nend $nap$;")
