project "Editor"
    location "%{wks.location}/%{prj.name}"
    objdir ("%{wks.location}/obj/%{prj.name}/"..outputdir)
    targetdir ("%{wks.location}/bin/%{prj.name}/"..outputdir)

    debugdir (_MAIN_SCRIPT_DIR.."/Editor")

    kind "ConsoleApp"

    filter "configurations:Dist"
        kind "WindowedApp"

    filter {}

    includedirs {
        "include/",
        "include/Editor/",
        "include/Vendor/",
        "include/Vendor/imgui",
        "../Tin/include",
        "../Tin/include/vendor"
    }

    links {
        "opengl32",
        "Tin"
    }

    files {
        "include/**.h",
        "include/**.hpp",
        "src/**.cpp",
        "assets/**"
    }

    defines {"GLM_ENABLE_EXPERIMENTAL"}
