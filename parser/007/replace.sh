#!/bin/bash

set -x

file=$1

in_symb=$2
in_func=$3
in_type=$4
in_ast=$5

out_symb=$6
out_func=$7
out_type=$8
out_ast=$9

sed -i "s/ $in_symb / $out_symb /g" $file
sed -i "s/$in_func/$out_func/g" $file
sed -i "s/$in_type/$out_type/g" $file
sed -i "s/$in_ast/$out_ast/g" $file
