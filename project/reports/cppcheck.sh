#!/bin/bash

# Analyzer configuration.
. ../../.cppcheck

ORIG_WD="`pwd`"
REPORT_DIR="${ORIG_WD}/report.cppcheck"

rm -fr $REPORT_DIR

# Print the skipped directories taken from the config file.
for DROP_ITEM in $IGNORE_DIRS ; do
    if [[ $DROP_ITEM != *-i ]] ; then
        echo "Skipped dir: $DROP_ITEM"
    fi
done

echo "Cppcheck defines     : $CPPCHECK_DEFINES"
echo "Cppcheck options     : $CPPCHECK_OPTIONS"
echo "Cppcheck suppressions: $CPPCHECK_SUPPRESSIONS"

# List sub-dirs with headers to append as cppcheck includes paths
HDIRS=$(find ../../ -name '*.h' -printf '%h\n' | sort -u)

for INCLUDE_PATH in $HDIRS ; do
    INCLUDE_DIRS+="-I $INCLUDE_PATH/ "
done

cppcheck -j$(nproc) \
         $CPPCHECK_DEFINES \
         --verbose \
         $CPPCHECK_OPTIONS \
         --enable=all \
         $CPPCHECK_SUPPRESSIONS \
         --xml-version=2 \
         --output-file=report.cppcheck.xml \
         $IGNORE_DIRS \
         $INCLUDE_DIRS \
         ../../

cppcheck-htmlreport --file=report.cppcheck.xml \
                    --report-dir=$REPORT_DIR \
                    --source-dir=. \
                    --title="BronksGL"
