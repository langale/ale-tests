#!/bin/bash

for f in make-*.py; do
	echo "    Running $f"
	python3 $f all
done
