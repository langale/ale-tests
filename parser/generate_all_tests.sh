#!/bin/bash

for d in 000 001 002 003 004 005 006 007 008 009 010; do
	echo "Directory: $d"
	cd $d/scripts

	./run.sh
	mv test_* ..

	cd ../../
done
