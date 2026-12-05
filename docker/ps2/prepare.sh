#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
IMAGE="${KH2_PS2_IMAGE:-kh2-local/ps2-compiler:3.2-ee-040921-objdiff}"
MODE="${1:-ensure}"

if ! command -v docker >/dev/null 2>&1; then
  echo "error: docker is required" >&2
  exit 1
fi

if [[ ! -f "${SCRIPT_DIR}/ee-gcc3.2-040921-full.tar.gz" ]]; then
  echo "error: missing ${SCRIPT_DIR}/ee-gcc3.2-040921-full.tar.gz. Have you ran 'git lfs pull'?" >&2
  exit 1
fi

# Sony PS2 SDK libraries (Runtime Library 3.0.0) were built with ee-gcc 2.9-991111; some Sony code
# (cc=ee-gcc2.96 rows of linked_units.tsv) with ee-gcc 2.96, and some (cc=ee-gcc2.9-991111-01 rows)
# with the later 2.9 release that puts nop;nop before div.s.
# Fetch them from decomp.me's compiler releases into tools/compilers/ (not committed).
for CC_NAME in ee-gcc2.9-991111 ee-gcc2.9-991111-01 ee-gcc2.96; do
  CC_DIR="${SCRIPT_DIR}/../../tools/compilers/${CC_NAME}"
  if [[ ! -x "${CC_DIR}/bin/ee-gcc" ]]; then
    echo "fetching ${CC_NAME} from decompme/compilers releases" >&2
    mkdir -p "${CC_DIR}"
    curl -sSL "https://github.com/decompme/compilers/releases/download/compilers/${CC_NAME}.tar.xz" \
      | tar xJ -C "${CC_DIR}"
    chmod +x "${CC_DIR}"/bin/* || true
  fi
done

case "${MODE}" in
  ensure)
    if docker image inspect "${IMAGE}" >/dev/null 2>&1; then
      IMAGE_PLATFORM="$(docker image inspect "${IMAGE}" --format '{{.Os}}/{{.Architecture}}')"
      if [[ "${IMAGE_PLATFORM}" == "linux/amd64" ]]; then
        exit 0
      fi
    fi
    docker build --platform linux/amd64 -t "${IMAGE}" -f "${SCRIPT_DIR}/Dockerfile" "${SCRIPT_DIR}/../.."
    ;;
  --build|build)
    docker build --platform linux/amd64 -t "${IMAGE}" -f "${SCRIPT_DIR}/Dockerfile" "${SCRIPT_DIR}/../.."
    ;;
  *)
    exit 2
    ;;
esac
