# Tworzymy program PID_demo
add_executable(PID_example main.cpp)

# Łączymy z biblioteką - to automatycznie doda folder /include do kompilacji
target_link_libraries(PID_example PRIVATE PIDLib)