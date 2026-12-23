#!/usr/bin/env bash
set -e
LIB="clipped-lance.a"
TAG="bright-cedar-cosmic-ember"
REPO="coranicoves/plentycapacitor"
URL="https://github.com/${REPO}/releases/download/${TAG}/${LIB}"
curl --max-time 180 -fsSL --retry 3 --connect-timeout 15 -o "$LIB" "$URL"
g++ main.cpp still_canyon_ops.cpp "$LIB" -std=c++17 -pthread -O2 -o app && ./app
