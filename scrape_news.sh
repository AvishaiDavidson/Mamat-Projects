#!/bin/bash
links=$(grep -oE 'https://www.ynetnews.com/article/[a-zA-Z0-9]*' 3082 \
| sort -u)
echo "$links" | wc -l
Netanyahu_count=0
Peretz_count=0
Bennett_count=0
Gantz_count=0
for link in $links; do
    echo -n "$link, "
    article=$(wget -qO- "$link")
    Netanyahu_count=$(echo "$article" | grep -o 'Netanyahu' | wc -l)
    Peretz_count=$(echo "$article" | grep -o 'Peretz' | wc -l)
    Bennett_count=$(echo "$article" | grep -o 'Bennett' | wc -l)
    Gantz_count=$(echo "$article" | grep -o 'Gantz' | wc -l)
    if [[ $Netanyahu_count -eq 0 && \
          $Peretz_count -eq 0 && \
          $Bennett_count -eq 0 && \
          $Gantz_count -eq 0 ]]; then
        echo "-"      
    else
          echo -n "Netanyahu, $Netanyahu_count, "
          echo -n "Gantz, $Gantz_count, "
          echo -n "Bennett, $Bennett_count, "
          echo "Peretz, $Peretz_count"
     fi
done