#!/usr/bin/env sh

make

if [ $? -ne 0 ]; then
  echo "Error: Compilation fail"
  exit 1
fi

mkdir -p ~/.local/bin
rm -f ~/.local/bin/ccret
ln -s "$(pwd)/bin/ccret" ~/.local/bin/ccret

echo "Installed: ccret -> $(pwd)/bin/ccret"