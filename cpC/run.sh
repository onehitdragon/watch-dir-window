#!/bin/bash

g++ cpC.c -o cpC
./cpC ./test/source/abc.txt ./test/dest/abc-copy

comp .\\test\\source\\abc.txt .\\test\\dest\\abc-copy