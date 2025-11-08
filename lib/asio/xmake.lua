function use_asio()
    add_includedirs(path.join(LIB_DIR, "asio"))
    add_syslinks("ws2_32", "mswsock")
    add_defines("_WIN32_WINNT=0x0A00")
end
