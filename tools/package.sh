#!/usr/bin/env bash
# Dong goi bai nop Lab 01 thanh <MSSV>.zip dung cau truc de bai:
#   <MSSV>.zip
#   |- project_01_source/   (chi cac tep da commit trong git, khong co file build)
#   `- project_01_report/   (dung mot tep PDF bao cao)
#
# Cach dung (tren Linux/WSL, tu bat ky thu muc nao trong repo):
#   tools/package.sh                       # lay PDF duy nhat trong project_01_report/
#   tools/package.sh duong/dan/bao_cao.pdf # chi dinh PDF bao cao
#
# Truoc khi nen, script kiem tra ban sao se nop: bien dich bang ca make va "g++ *.cpp",
# chay ./dh voi seed co dinh va doi chieu ket qua "Đúng". Sau khi nen, liet ke va kiem tra file zip.
set -euo pipefail

NAME="24120026-24120088-24120155"

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# Repo nam tren o Windows (/mnt/...) co the bi git tu choi vi "dubious ownership" khi chay trong WSL.
git() { command git -c safe.directory="$ROOT" "$@"; }
cd "$ROOT"

die() {
    echo "LOI: $*" >&2
    exit 1
}

# ---- 1. Chon PDF bao cao ----
if [ "$#" -ge 1 ]; then
    REPORT="$1"
    [ -f "$REPORT" ] || die "khong tim thay tep bao cao: $REPORT"
else
    mapfile -t pdfs < <(find project_01_report -maxdepth 1 -type f -name '*.pdf' | sort)
    [ "${#pdfs[@]}" -eq 1 ] || die "project_01_report/ can dung 1 tep PDF, dang co ${#pdfs[@]}. Chi dinh tep bang: tools/package.sh <bao_cao.pdf>"
    REPORT="${pdfs[0]}"
fi
case "$REPORT" in *.pdf) ;; *) die "tep bao cao phai la PDF: $REPORT" ;; esac

# ---- 2. Kiem tra ma nguon da commit het chua ----
if [ -n "$(git status --porcelain -- project_01_source)" ]; then
    git status --short -- project_01_source >&2
    die "project_01_source/ con thay doi chua commit; commit truoc de bai nop khop voi repo"
fi

# ---- 3. Dung ban sao se nop trong thu muc tam ----
STAGE="$(mktemp -d)"
trap '[ -n "${STAGE:-}" ] && rm -rf -- "$STAGE"' EXIT
mkdir -p "$STAGE/project_01_source" "$STAGE/project_01_report"

# Chi lay tep git dang theo doi (bo build/, dh, *.d, ...); bo .gitkeep
git ls-files -z -- project_01_source | while IFS= read -r -d '' f; do
    [ "$(basename "$f")" = ".gitkeep" ] && continue
    mkdir -p "$STAGE/$(dirname "$f")"
    cp -- "$f" "$STAGE/$f"
done
cp -- "$REPORT" "$STAGE/project_01_report/"

# ---- 4. Thu bien dich va chay tren ban sao ----
CHECK="$(mktemp -d)"
trap '[ -n "${STAGE:-}" ] && rm -rf -- "$STAGE"; [ -n "${CHECK:-}" ] && rm -rf -- "$CHECK"' EXIT
cp -r -- "$STAGE/project_01_source" "$CHECK/by_make"
cp -r -- "$STAGE/project_01_source" "$CHECK/by_glob"

echo "== Bien dich bang make"
make -s -C "$CHECK/by_make" >/dev/null || die "make that bai"
echo "== Bien dich bang g++ -std=c++14 *.cpp"
(cd "$CHECK/by_glob" && g++ -std=c++14 -O2 *.cpp -o dh) || die "g++ *.cpp that bai"

for dir in by_make by_glob; do
    out="$("$CHECK/$dir/dh" --seed 00112233)" || die "./dh ($dir) thoat voi ma loi"
    echo "$out" | grep -q "Quá trình tính toán đúng không? Đúng" || die "./dh ($dir) khong in ket qua Đúng"
done
echo "== ./dh chay dung voi ca hai cach bien dich"

# ---- 5. Nen va kiem tra ----
OUT="$ROOT/$NAME.zip"
rm -f -- "$OUT"
(cd "$STAGE" && zip -qr -X "$OUT" project_01_source project_01_report)
unzip -tq "$OUT" >/dev/null || die "file zip bi loi"

echo "== Noi dung $NAME.zip"
unzip -Z1 "$OUT" | sed 's/^/  /'
if unzip -Z1 "$OUT" | grep -qE '(^|/)(build/|dh$|.*\.(o|d|zip)$)'; then
    die "zip chua file build hoac file zip; kiem tra lai"
fi
echo
echo "Xong: $OUT ($(du -h "$OUT" | cut -f1))"
echo "Bao cao: $(basename "$REPORT")"
