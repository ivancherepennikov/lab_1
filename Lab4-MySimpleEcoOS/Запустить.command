#!/bin/sh
set -eu
cd "$(dirname "$0")"
PATH="$PWD/../../work/lab4-runtime/bin:/opt/homebrew/bin:/usr/local/bin:$PATH"
export PATH
exec ./run.sh
