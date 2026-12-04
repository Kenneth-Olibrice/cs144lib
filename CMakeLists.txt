# This is the same version as the cs144 repo.
# DO NOT EDIT THESE LINES
cmake_minimum_required (VERSION 3.24.2)
project (cs144_project)


# This means all .cc files in "src/" get compiled into the resulting executable, with the
# one containing your main() function being the start point of execution. The executable
# will be called check7, but you can change that if you want by replacing "check7"
# everywhere in this file with your desired name
add_executable (check7 src/main.cc)


target_include_directories (check7 PRIVATE include)
target_link_libraries (check7 ${PROJECT_SOURCE_DIR}/lib/libimp_optimized.a)
target_link_libraries (check7 ${PROJECT_SOURCE_DIR}/lib/libutil_optimized.a)