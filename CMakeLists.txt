cmake_minimum_required(VERSION 3.20)

project(KarmaTrail LANGUAGES CXX)

add_executable(karma-trail karma.cpp per.hpp)
target_compile_features(karma-trail PRIVATE cxx_std_23)
set_target_properties(karma-trail PROPERTIES CXX_EXTENSIONS OFF)

if(MSVC)
    target_compile_options(karma-trail PRIVATE /EHsc)
endif()
