#!/bin/bash
/home/mamat/Projects/HW0/Q3/edit_dist < \
 /home/mamat/Projects/HW0/Q3/edit_dist.in \
 | diff - /home/mamat/Projects/HW0/Q3/edit_dist.out && echo PASS || echo FAIL
