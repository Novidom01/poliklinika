cmake_minimum_required(VERSION 3.10)
project(PolyclinicPriorityQueue)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(polyclinic
    main.cpp
    patient.cpp
    priority_queue.cpp
    patient_service.cpp
    input_utils.cpp
)
