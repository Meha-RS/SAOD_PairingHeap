set terminal pngcairo enhanced font "Times New Roman,11" size 1200,800
set output "../plot2.png"

set title "Все элементы: извлечение и decrease-key (на операцию)"
set xlabel "n (количество элементов)"
set ylabel "время на операцию, с"
set logscale y
set grid
set key top left

plot "<awk '/^Таблица 2/{f=1;next} f && $1+0==$1 {print $1,$2,$3,$4,$5}' plot_data.txt" using 1:2 with linespoints lw 2 pt 7 title "minheap extractmin", \
     "<awk '/^Таблица 2/{f=1;next} f && $1+0==$1 {print $1,$2,$3,$4,$5}' plot_data.txt" using 1:3 with linespoints lw 2 pt 5 title "pairheap extractmin", \
     "<awk '/^Таблица 2/{f=1;next} f && $1+0==$1 {print $1,$2,$3,$4,$5}' plot_data.txt" using 1:4 with linespoints lw 2 pt 9 title "minheap decrease", \
     "<awk '/^Таблица 2/{f=1;next} f && $1+0==$1 {print $1,$2,$3,$4,$5}' plot_data.txt" using 1:5 with linespoints lw 2 pt 11 title "pairheap decrease"
