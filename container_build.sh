#!/bin/bash

# Do NOT run this script yourself. This script is exlusively used by the
# DockerFile during a multi-stage build process for container images.

apt-get update && \
    apt-get install -y libflint-dev libgmp-dev libmpfr-dev && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

cd FIRE7
./configure --enable-zlib --enable-zstd --enable-snappy --enable-tcmalloc --enable-debug --flint-tune-generic --no-install-flint
# lock file for preventing "git submodule" command conflicts when running make with -j$n
export FIRE_GIT_LOCK=${PWD}/.fire_git_lock
make dep -j$(nproc)
make -j$(nproc)
make mpi -j$(nproc)
rm -f $FIRE_GIT_LOCK
cd ..

./package.sh # produce FIRE7.tar.gz
mkdir -p /local
mv FIRE7.tar.gz /local/
cd /local
tar -xzf FIRE7.tar.gz
