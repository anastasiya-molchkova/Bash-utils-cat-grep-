#!/bin/bash

FILE1 = "test_files/f1.txt"
FILE2 = "test_files/f2.txt"
FILE3 = "test_files/f3.txt"

CAT_RES = "cat_result.tst"
MY_RES = "my_result.tst"

CLEAR="rm -rf *.tst"

ERR_BCK='\033[101m\033[97m'
SCC_BGD='\033[102m\033[30m'
STD_CLR='\033[0m'           # No Color

OS="$(uname -s)"
case "$OS" in
    Linux*)     MACHINE=Linux;;
    Darwin*)    MACHINE=Mac;;
esac

function cat_check {
    for CMD in "${ARR[@]}"
    do
        cat $CMD > $CAT_RES
        ./s21_cat $CMD > $MY_RES
        diff -q $CAT_RES $MY_RES >/dev/null && echo -e "TEST ${CMD} ${SCC_BGD}SUCCESS${STD_CLR}" || echo -e "Test cat ${CMD} ${ERR_BCK}FAIL${STD_CLR}"
        $CLEAR
    done
}

echo ""
echo "          1-option tests:"
ARR=(
    "-n ${FILE1}"
    "-b ${FILE1}"
    "-s ${FILE1}"
    "-e ${FILE1}"
    "-t ${FILE1}"
    "-v ${FILE3}"
    "-n ${FILE1} ${FILE2}"
    "-b ${FILE1} ${FILE2}"
)
cat_check $ARR

echo ""
echo "          2-options tests:"
ARR=(
    "-nb ${FILE1}"
    "-ne ${FILE1}"
    "-nt ${FILE1}"
    "-be ${FILE1}"
    "-bs ${FILE1}"
    "-nb ${FILE2}"
    "-ne ${FILE2}"
    "-nt ${FILE2}"
    "-be ${FILE2}"
    "-bs ${FILE2}"
    "-ne ${FILE1} ${FILE2}"
    "-nv ${FILE3}"
    "-ve ${FILE3}"
)
cat_check $ARR

echo ""
echo "          Multy-options tests:"
ARR=(
    "-ben ${FILE1}"
    "-bens ${FILE1}"
    "-bens ${FILE2}"
    "-bens ${FILE1} ${FILE2}"
    "-benst ${FILE1}"
    "-benstv ${FILE1}"
    "-benst ${FILE2}"
    "-benstv ${FILE2}"
    "-nb ${FILE1}"
    "-en ${FILE1} ${FILE2} ${FILE3}"
    "-en ${FILE3}"
    "-bens ${FILE1} ${FILE2} ${FILE3}"
    "-estb ${FILE1} ${FILE2}"
    "-be ${FILE1} ${FILE2}"
    "-ben ${FILE1} ${FILE2}"
    "-bens ${FILE1} ${FILE2}"
    "-benst ${FILE1} ${FILE2} ${FILE3}"
    "-benstv ${FILE1} ${FILE2} ${FILE3}"
    "-vtsneb ${FILE1} ${FILE2} ${FILE3}"
)
cat_check $ARR

if [ "$MACHINE" = "Linux" ]; then
echo ""
echo "          GNU-options tests:"
ARR=(
    "--number ${FILE1}"
    "--number-nonblank ${FILE1}"
    "--squeeze-blank ${FILE1}"
    "-E ${FILE1}"
    "--show-ends ${FILE1}"
    "-T ${FILE1}"
    "--show-tabs ${FILE1}"
    "--number ${FILE2}"
    "--number-nonblank ${FILE2}"
    "--squeeze-blank ${FILE2}"
    "-E ${FILE2}"
    "--show-ends ${FILE2}"
    "-T ${FILE2}"
    "--show-tabs ${FILE2}"
    "--show-nonprinting ${FILE3}"
    "--number-nonblank ${FILE1} ${FILE2}"
    "--squeeze-blank ${FILE1} ${FILE2}"
)
cat_check $ARR


echo ""
echo "          Multy-options GNU tests:"
ARR=(
    "--number --show-ends ${FILE1}"
    "--number --show-ends ${FILE1} -v ${FILE3}"
    "--squeeze-blank ${FILE1}"
    "--number --squeeze-blank --show-ends ${FILE1} ${FILE2}"
    "--number-nonblank --squeeze-blank --show-ends ${FILE1} ${FILE2}"
    "-EsTv ${FILE3}"
    "--show-tabs ${FILE2} -bens ${FILE1}"
    "--show-nonprinting ${FILE1} -bes ${FILE2} ${FILE3}"
)
cat_check $ARR

fi
