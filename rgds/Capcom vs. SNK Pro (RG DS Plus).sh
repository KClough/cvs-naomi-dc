#!/bin/sh
# Capcom vs. SNK Pro for BananaOS on the RG DS Plus: everything is in cvspro-rgds/ (launch.sh)
exec sh "$(cd "$(dirname "$0")" && pwd)/cvspro-rgds/launch.sh" "$@"
