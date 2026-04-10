#/bin/bash

for i in `seq 0 9`; do
	name=make_tests_"$i"xy.py
	if [ -f $name ]; then
		echo "    Running $name"
		python3 $name all
	fi
done

python3 make_tests_900.py
python3 make_tests_901.py
python3 make_tests_910.py
