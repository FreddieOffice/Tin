workspace "Tin"
    configurations {"Debug", "Release", "Dist"}
    platforms {"x64"}
    architecture "x86_64"

    location "build"
    outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

    language "C++"
    cppdialect "C++23"

    -- Turn off exceptions and RTTI for more performance
    exceptionhandling "Off"
    rtti "Off"

    -- Windows configurations
    filter "system:Windows"
        staticruntime "On"
        systemversion "latest"
        usestandardpreprocessor "On"
        defines {"NOMINMAX", "WIN32_LEAN_AND_MEAN"}

    filter {}

    -- Configurations
    filter "configurations:Debug"
        defines "TIN_DEBUG"
        symbols "On"
        optimize "Off"
        runtime "Debug"

    filter "configurations:Release"
        defines "TIN_RELEASE"
        symbols "Off"
        optimize "Speed"
        runtime "Release"

    filter "configurations:Dist"
        defines "TIN_DIST"
        symbols "Off"
        optimize "Speed"
        runtime "Release"

    filter {}

    include "Tin"
    include "Editor"
