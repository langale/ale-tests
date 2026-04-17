#!/bin/bash

for f in make_*.py; do
	echo "    Running $f"
	python3 $f all
done
