#!/bin/bash

FILE1="test_files/f1.txt"
FILE2="test_files/f2.txt"
FILE3="test_files/f3.txt"
FILE4="test_files/f4.txt"
FILE5="test_files/test_1_cat.txt"
FILE6="test_files/test_2_cat.txt"
FILE7="test_files/test_3_cat.txt"
FILE8="test_files/test_4_cat.txt"
FILE9="test_files/test_5_cat.txt"
FILE10="test_files/test_6_cat.txt"
FILE11="test_files/test_case_cat.txt"
FILE12="test_files/test_file_1.txt"
FILE13="test_files/test_file_2.txt"
FILE14="test_files/test_file_3.txt"
FILE15="test_files/test2.txt"

CAT_RES="cat_result.tst"
MY_RES="my_result.tst"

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
        diff -q $CAT_RES $MY_RES >/dev/null && echo -e "TEST ${CMD} ${SCC_BGD}SUCCESS${STD_CLR}" || echo -e "TEST ${CMD} ${ERR_BCK}FAIL${STD_CLR}"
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

echo ""
echo "          Additional files tests:"
ARR=(
    "-n ${FILE4}"
    "-b ${FILE4}"
    "-s ${FILE4}"
    "-e ${FILE4}"
    "-t ${FILE4}"
    "-v ${FILE4}"
    "-nt ${FILE4}"
    "-nv ${FILE4}"
    "-ve ${FILE4}"
    "-nb ${FILE4}"
    "-en ${FILE4}"
    "-eb ${FILE4}"
    "-bs ${FILE4}"
    "-ns ${FILE4}"
    "-ben ${FILE4}"
    "-bes ${FILE4}"
    "-bens ${FILE4}"
    "-best ${FILE4}"
    "-benst ${FILE4}"
    "-benstv ${FILE4}"
)
cat_check $ARR

echo ""
echo "          Additional files tests:"
ARR=(
    "-n ${FILE5}"
    "-b ${FILE5}"
    "-s ${FILE5}"
    "-e ${FILE5}"
    "-t ${FILE5}"
    "-v ${FILE5}"
    "-nt ${FILE5}"
    "-nv ${FILE5}"
    "-ve ${FILE5}"
    "-nb ${FILE5}"
    "-en ${FILE5}"
    "-eb ${FILE5}"
    "-bs ${FILE5}"
    "-ns ${FILE5}"
    "-ben ${FILE5}"
    "-bes ${FILE5}"
    "-bens ${FILE5}"
    "-best ${FILE5}"
    "-benst ${FILE5}"
    "-benstv ${FILE5}"
)
cat_check $ARR

echo ""
echo "          Additional files tests:"
ARR=(
    "-n ${FILE6}"
    "-b ${FILE6}"
    "-s ${FILE6}"
    "-e ${FILE6}"
    "-t ${FILE6}"
    "-v ${FILE6}"
    "-nt ${FILE6}"
    "-nv ${FILE6}"
    "-ve ${FILE6}"
    "-nb ${FILE6}"
    "-en ${FILE6}"
    "-eb ${FILE6}"
    "-bs ${FILE6}"
    "-ns ${FILE6}"
    "-ben ${FILE6}"
    "-bes ${FILE6}"
    "-bens ${FILE6}"
    "-best ${FILE6}"
    "-benst ${FILE6}"
    "-benstv ${FILE6}"
)
cat_check $ARR

echo ""
echo "          Additional files tests:"
ARR=(
    "-n ${FILE7}"
    "-b ${FILE7}"
    "-s ${FILE7}"
    "-e ${FILE7}"
    "-t ${FILE7}"
    "-v ${FILE7}"
    "-nt ${FILE7}"
    "-nv ${FILE7}"
    "-ve ${FILE7}"
    "-nb ${FILE7}"
    "-en ${FILE7}"
    "-eb ${FILE7}"
    "-bs ${FILE7}"
    "-ns ${FILE7}"
    "-ben ${FILE7}"
    "-bes ${FILE7}"
    "-bens ${FILE7}"
    "-best ${FILE7}"
    "-benst ${FILE7}"
    "-benstv ${FILE7}"
)
cat_check $ARR

echo ""
echo "          Additional files tests:"
ARR=(
    "-n ${FILE8}"
    "-b ${FILE8}"
    "-s ${FILE8}"
    "-e ${FILE8}"
    "-t ${FILE8}"
    "-v ${FILE8}"
    "-nt ${FILE8}"
    "-nv ${FILE8}"
    "-ve ${FILE8}"
    "-nb ${FILE8}"
    "-en ${FILE8}"
    "-eb ${FILE8}"
    "-bs ${FILE8}"
    "-ns ${FILE8}"
    "-ben ${FILE8}"
    "-bes ${FILE8}"
    "-bens ${FILE8}"
    "-best ${FILE8}"
    "-benst ${FILE8}"
    "-benstv ${FILE8}"
)
cat_check $ARR

echo ""
echo "          Additional files tests:"
ARR=(
    "-n ${FILE9}"
    "-b ${FILE9}"
    "-s ${FILE9}"
    "-e ${FILE9}"
    "-t ${FILE9}"
    "-v ${FILE9}"
    "-nt ${FILE9}"
    "-nv ${FILE9}"
    "-ve ${FILE9}"
    "-nb ${FILE9}"
    "-en ${FILE9}"
    "-eb ${FILE9}"
    "-bs ${FILE9}"
    "-ns ${FILE9}"
    "-ben ${FILE9}"
    "-bes ${FILE9}"
    "-bens ${FILE9}"
    "-best ${FILE9}"
    "-benst ${FILE9}"
    "-benstv ${FILE9}"
)
cat_check $ARR

#echo ""
#echo "          Additional files tests:"
#ARR=(
#    "-n ${FILE10}"
#    "-b ${FILE10}"
#    "-s ${FILE10}"
#    "-e ${FILE10}"
#    "-t ${FILE10}"
#    "-v ${FILE10}"
#    "-nt ${FILE10}"
#    "-nv ${FILE10}"
#    "-ve ${FILE10}"
#    "-nb ${FILE10}"
#    "-en ${FILE10}"
#    "-eb ${FILE10}"
#    "-bs ${FILE10}"
#    "-ns ${FILE10}"
#    "-ben ${FILE10}"
#    "-bes ${FILE10}"
#    "-bens ${FILE10}"
#    "-best ${FILE10}"
#    "-benst ${FILE10}"
#    "-benstv ${FILE10}"
#)
#cat_check $ARR

echo ""
echo "          Additional files tests:"
ARR=(
    "-n ${FILE11}"
    "-b ${FILE11}"
    "-s ${FILE11}"
    "-e ${FILE11}"
    "-t ${FILE11}"
    "-v ${FILE11}"
    "-nt ${FILE11}"
    "-nv ${FILE11}"
    "-ve ${FILE11}"
    "-nb ${FILE11}"
    "-en ${FILE11}"
    "-eb ${FILE11}"
    "-bs ${FILE11}"
    "-ns ${FILE11}"
    "-ben ${FILE11}"
    "-bes ${FILE11}"
    "-bens ${FILE11}"
    "-best ${FILE11}"
    "-benst ${FILE11}"
    "-benstv ${FILE11}"
)
cat_check $ARR
