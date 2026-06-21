if(CONFIG_AADHARSH_PUSH_BUTTON)

    # 1. Initialize the Zephyr library for this module
    zephyr_library()

    # 2. Add your header path globally
    zephyr_include_directories(include)

    # 3. Compile the driver source
    zephyr_library_sources(aadharsh_push_btn.c)

    # 4. Generate the syscall plumbing using the exact module path variable
    zephyr_syscall_header(${ZEPHYR_AADHARSH_DRIVERS_MODULE_DIR}/include/aadharsh_push_btn.h)

endif()