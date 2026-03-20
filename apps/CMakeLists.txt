add_executable(circuitsim_cli
  cli/main.cpp
)

target_link_libraries(circuitsim_cli
  PRIVATE
    circuitsim
)
