set terminal pngcairo enhanced font "Times New Roman,11" size 1200,800
set output "../plot3.png"

set title "Уменьшение ключа (одна операция)"
set xlabel "n (количество элементов)"
set ylabel "время, с"
set grid
set key top left

plot "<awk '/^Таблица 1/{f=1;next} /^Таблица 2/{f=0} f && $1+0==$1 {print $1,$2,$3,$4,$5}' plot_data.txt" using 1:4 with linespoints lw 2 pt 9 title "minheap decrease", \
     "<awk '/^Таблица 1/{f=1;next} /^Таблица 2/{f=0} f && $1+0==$1 {print $1,$2,$3,$4,$5}' plot_data.txt" using 1:5 with linespoints lw 2 pt 11 title "pairheap decrease"
