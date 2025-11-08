add_rules("mode.debug", "mode.release")

LIB_DIR = "lib"

includes(path.join(LIB_DIR, "asio"))
includes(path.join(LIB_DIR, "json"))
includes(path.join(LIB_DIR, "rang"))

function set_binary()
    set_kind("binary")
    set_plat("mingw")
    set_arch("x86_64")
    set_languages("c++17")
    add_ldflags("-static", {force = true})
    set_installdir("bin")
end

target("test")
    set_binary()
    use_rang()
    add_files("src/test.cpp")

target("client")
    set_binary()
    use_asio()
    use_json()
    use_rang()
    add_includedirs("inc/network", "inc/game")
    add_files("src/client.cpp")

target("server")
    set_binary()
    use_asio()
    use_json()
    add_includedirs("inc/network", "inc/game")
    add_files("src/server.cpp")
