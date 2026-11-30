#!/bin/sh
# SPDX-License-Identifier: GPL-2.0+
#
# Compiles the device trees of the P102x, T104x and T208x RDB boards from
# Linux, which describe the boards to QEMU's ppce500 machine.
#
# usage: LINUX_TAG=<tag> rdb-dtbs.sh <output dir>

set -e

out=$(realpath -m "$1")
mkdir -p "$out"

git clone -q --depth 1 --branch "${LINUX_TAG:?}" --filter=blob:none --sparse \
	https://github.com/torvalds/linux linux
cd linux
git sparse-checkout set arch/powerpc/boot/dts scripts/dtc/include-prefixes \
	include/dt-bindings

for board in p1020rdb-pc_32b p1020rdb-pc_36b p1020rdb-pd t1042d4rdb \
	     t2080rdb; do
	cpp -nostdinc -I arch/powerpc/boot/dts -I arch/powerpc/boot/dts/fsl \
		-I scripts/dtc/include-prefixes -I include -undef -D__DTS__ \
		-x assembler-with-cpp arch/powerpc/boot/dts/fsl/$board.dts \
		-o $board.dts.pp
	dtc -q -i arch/powerpc/boot/dts/fsl -I dts -O dtb \
		-o "$out/$board.dtb" $board.dts.pp
done
