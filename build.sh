#!/bin/bash
# usage (from Windows): wsl bash /mnt/<drive>/<path>/build.sh [make arguments]
export PS2DEV=${PS2DEV:-/usr/local/ps2dev} PS2SDK=${PS2SDK:-/usr/local/ps2dev/ps2sdk}
export PATH=$PATH:$PS2DEV/bin:$PS2DEV/ee/bin:$PS2DEV/iop/bin:$PS2SDK/bin
cd "$(dirname "$0")" && make "$@"
