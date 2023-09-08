transferfile=$1
iconv -f GB2312 -t UTF-8  ${transferfile} > tmp
mv tmp ${transferfile}