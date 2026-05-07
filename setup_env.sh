#!/bin/bash

# إنشاء المجلدات الأساسية إذا لم تكن موجودة
mkdir -p ~/myos/proc
mkdir -p ~/myos/sys
mkdir -p ~/myos/dev
mkdir -p ~/myos/bin
mkdir -p ~/myos/etc

echo "Directories created in ~/myos"
ls -F ~/myos