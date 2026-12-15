set title "Evolution du stock de nourriture"
set xlabel "Jour"
set ylabel "Quantite de nourriture"

plot "evolution.txt" using 1:5 with linespoints title "FoodStock"