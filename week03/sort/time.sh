
# echo -n sort1; { time ./sort1 random10000.txt > /dev/null; } 2>&1 | grep real | awk '{printf "\t"$0"\n"}'

for sort in sort1 sort2 sort3;do
    for n in 5000 10000 50000;do
        for file in random reversed sorted;do
            echo -n "${sort}=${n}=${file}"; { time ./${sort} ${file}${n}.txt > /dev/null; } 2>&1 | grep real | awk '{printf "\t"$0"\n"}'
        done
    done
    echo "========="
done &> time.log
