file(GLOB BENCH_SOURCES *.cpp *.c)

foreach(bench_file ${BENCH_SOURCES})
    get_filename_component(bench_name ${bench_file} NAME_WE)
    add_executable(${bench_name} ${bench_file})
    target_link_libraries(${bench_name} PRIVATE option_pricer)
endforeach()
