#!/bin/bash

for i in `seq 0 3`; do
	python3 make_tests_0"$i"x.py
done

for i in `seq 0 7`; do
	python3 make_tests_1"$i"x.py
done
