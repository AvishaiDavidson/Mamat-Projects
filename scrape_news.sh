#!/bin/bash
links=$(wget -qO- "https://www.ynetnews.com/category/3082" | \
    grep -oE 'https://www\.ynetnews\.com/article/[a-zA-Z0-9]+' | \
    sort -u) #get the links of all the articles

echo "$links" | wc -l  #print the number of links found

for link in $links; do
    echo -n "$link, " #print the link first
    article=$(wget -qO- "$link")
    # Count the occurrences of each politician's name in the article:
    Netanyahu_count=$(echo "$article" | grep -o 'Netanyahu' | wc -l)
    Peretz_count=$(echo "$article" | grep -o 'Peretz' | wc -l)
    Bennett_count=$(echo "$article" | grep -o 'Bennett' | wc -l)
    Gantz_count=$(echo "$article" | grep -o 'Gantz' | wc -l)

    if [[ $Netanyahu_count -eq 0 && \
          $Peretz_count -eq 0 && \
          $Bennett_count -eq 0 && \
          $Gantz_count -eq 0 ]]; then #check if anyof the politicians were 
                                      #mentioned in the article
        echo "-"      
    else #print the counts of each politician's name in the article
          echo -n "Netanyahu, $Netanyahu_count, "
          echo -n "Gantz, $Gantz_count, "
          echo -n "Bennett, $Bennett_count, "
          echo "Peretz, $Peretz_count"
     fi
done