# C
add_subdirectory(C/CJSMin)
add_subdirectory(C/Zlib)

# C++
add_subdirectory(Cpp/Backward)
add_subdirectory(Cpp/BetterEnums)
add_subdirectory(Cpp/Boost)
add_subdirectory(Cpp/Date)
add_subdirectory(Cpp/FantasyName)
add_subdirectory(Cpp/ImmutableString)
add_subdirectory(Cpp/Json)
add_subdirectory(Cpp/LRUCache)
add_subdirectory(Cpp/MicroPather)
add_subdirectory(Cpp/ObjectThreadsafe)
add_subdirectory(Cpp/PPKAssert)
add_subdirectory(Cpp/SpdLog)
add_subdirectory(Cpp/WebView)

# JavaScript
add_subdirectory(JavaScript)

# Code that uses them reaches their headers as system headers, so its own
# warnings stay its own
set_target_properties(
    CJSMin Zlib Backward BetterEnums Boost Date FantasyName ImmutableString Json LRUCache MicroPather
    ObjectThreadsafe PPKAssert SpdLog WebView
    PROPERTIES SYSTEM TRUE)
