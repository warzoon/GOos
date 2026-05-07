#!/bin/bash

case "$1" in
    run)
        bash ~/GOOSS/run_goos.sh
        ;;
    clean)
        rm ~/rootfs.cpio.gz
        echo "Cleaned up built files."
        ;;
    *)
        echo "Usage: goos {run|clean}"
        ;;
esac