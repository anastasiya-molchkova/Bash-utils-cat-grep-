#!/bin/bash

FILE1="test_files/f1.txt"
FILE2="test_files/f2.txt"
FILE3="test_files/f3.txt"
FILE4="test_files/f4.txt"
PTRN="test_files/ptrns.txt"

GREP_RES="grep_result.tst"
MY_RES="my_result.tst"

CLEAR="rm -rf *.tst"

ERR_BCK='\033[101m\033[97m'
SCC_BGD='\033[102m\033[30m'
STD_CLR='\033[0m'           # No Color

function grep_check {
    for CMD in "${ARR[@]}"
    do
        grep $CMD > $GREP_RES
        ./s21_grep $CMD > $MY_RES
        diff -q $GREP_RES $MY_RES >/dev/null && echo -e "TEST ${CMD} ${SCC_BGD}SUCCESS${STD_CLR}" || echo -e "TEST ${CMD} ${ERR_BCK}FAIL${STD_CLR}"
        $CLEAR
    done
}

echo ""
echo "          1-option tests:"
ARR=(

    "-n it ${FILE1}"
    "-e was ${FILE1}"
    "-s it ${FILE1}"
    "-s it f7.txt"
    "-i WOW ${FILE1}"
    "-c line ${FILE1} ${FILE4}"
    "-h -e line -e task ${FILE1} ${FILE4}"
    "-l -e line -e difficult ${FILE1} ${FILE4}"
    "-o -e line -e difficult ${FILE2} ${FILE4}"
    "-v [0123456789] ${FILE3}"
    "-f ${PTRN} ${FILE4}"
)
grep_check $ARR

echo ""
echo "          2-options tests:"
ARR=(
    " -ie lIne ${FILE2}"
    " -ve line ${FILE2}"
    " -ce line ${FILE2}"
    " -le line ${FILE2}"
    " -he line ${FILE2}"
    " -he line ${FILE1} ${FILE2}"
    " -ce line ${FILE1} ${FILE2}"
    " -se line ${FILE2} ${FILE3}"
    " -se line f5.txt ${FILE3}"
    " -oe line ${FILE2} ${FILE3}"
    " -ne line ${FILE2}"
    " -e line -f ${PTRN} ${FILE2} ${FILE4}"
    " -iv liNE ${FILE2}"
    " -ic tasK ${FILE4}"
    " -il -e liNE -e TasK ${FILE2} ${FILE1} ${FILE4}"
    " -ih -e liNE -e TasK ${FILE2} ${FILE1} ${FILE4}"
    " -is -e liNE -e TasK no_file.txt ${FILE1} ${FILE4}"
    " -io task ${FILE4}"
    " -in task ${FILE4}"
    " -if ${PTRN} ${FILE4}"
    " -vc line ${FILE2} ${FILE1}"
    " -vl -e line -e task ${FILE2} ${FILE1} ${FILE4}"
    " -vh -e line -e task ${FILE2} ${FILE1} ${FILE4}"
    " -vs -e line -e task ${FILE2} ${FILE1} ${FILE4}"
    " -vs -e line -e task fer.txt ${FILE1} ${FILE4}"
    " -vo is ${FILE4}"
    " -vn line ${FILE1}"
    " -vf ${PTRN} ${FILE2}"
    " -vf ${PTRN} -e [qwrtpnmbv] ${FILE4}"
    " -cl -e line -e task ${FILE2} ${FILE1} ${FILE4}"
    " -ch -e line -e task ${FILE2} ${FILE1} ${FILE4}"
    " -cs -e line -e task ${FILE2} ${FILE1} ${FILE4}"
    " -cs -e line -e task fer.txt ${FILE1} ${FILE4}"
    " -co is ${FILE4}"
    " -cn line ${FILE2}"
    " -cf ${PTRN} ${FILE2}"
    " -cf ${PTRN} -e [qwrtpnmbv] ${FILE4}"
    " -lh -e line -e task ${FILE2} ${FILE1} ${FILE4}"
    " -ls -e line -e task ${FILE2} ${FILE1} ${FILE4}"
    " -ls -e line -e task fer.txt ${FILE1} ${FILE4}"
    " -lo right ${FILE4}"
    " -lo [ileng] ${FILE2} ${FILE1} ${FILE4}"
    " -ln line ${FILE1} ${FILE2}"
    " -lf ${PTRN} ${FILE2} ${FILE1} ${FILE4}"
    " -hs -e line -e task ${FILE2} ${FILE1} ${FILE4}"
    " -hs -e line -e task fer.txt ${FILE1} ${FILE4}"
    " -ho task ${FILE4}"
    " -ho is ${FILE2} ${FILE1} ${FILE4}"
    " -hn line ${FILE1} ${FILE2}"
    " -hf ${PTRN} ${FILE2} ${FILE1} ${FILE4}"
    " -so task ${FILE4}"
    " -so is ${FILE2} ${FILE1} ${FILE4}"
    " -so -e line -e task fer.txt ${FILE1} ${FILE4}"
    " -sn line ${FILE1} ${FILE2}"
    " -sf ${PTRN} ${FILE2} ${FILE1} ${FILE4}"
    " -sf ${PTRN} ${FILE2} f6.txt ${FILE4}"
    "-on line ${FILE1} ${FILE2}"
    " -of ${PTRN} ${FILE2} ${FILE1} ${FILE4}"
)
grep_check $ARR