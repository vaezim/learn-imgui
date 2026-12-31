#!/usr/bin/bash

find src/ -name *.h -o -name *.cpp | xargs clang-format -i
