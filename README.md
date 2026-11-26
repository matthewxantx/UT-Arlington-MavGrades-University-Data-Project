# UT-Arlington-MavGrades-University-Data-Project
Desktop application built in C++17 with gtkmm 4 that loads UT Arlington's MavGrades data and displays course, instructor, term, GPA, and drop-rate information in a searchable table. Features a custom text parser written without external libraries, a multi-class design split across .cpp/.hpp files, and a Makefile build for Linux.
I wrote the file parser from scratch in C++ to handle missing values, null fields, and courses with multiple instructors, and organized the code into separate loader and window classes with a Makefile build. I also managed the heap-allocated dialog objects to avoid memory leaks.
Skills: C++17, gtkmm 4 / GTK, GUI programming, file I/O, string parsing, memory management, Makefiles, Linux.
PLEASE NOTE!! allgradedata.json IS THE FILE FOR THE CLASS DATA FOR THE UNIVERSITY AS OF FALL 2026
