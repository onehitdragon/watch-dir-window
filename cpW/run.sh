#!/bin/bash

g++ cpW.c -o ./cpW -I ../include
./cpW ../test/source/không.txt ../test/dest/abc-copy.txt

# comp ..\\test\\source\\abc.txt ..\\test\\dest\\abc-copy.txt