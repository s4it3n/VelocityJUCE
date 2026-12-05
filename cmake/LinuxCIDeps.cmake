# GitHub-hosted Ubuntu runners do not ship the JUCE dev packages. The saved
# git credential can push this file, and it cannot push .github/workflows.
# Actions sets CI=true and allows passwordless sudo, so configure installs them
# before JUCE builds juceaide (which needs FreeType).
if (UNIX AND NOT APPLE AND "$ENV{CI}" STREQUAL "true")
    message(STATUS "VelocityJUCE: installing Linux packages for the CI runner")

    execute_process(
        COMMAND sudo apt-get update
        COMMAND_ERROR_IS_FATAL ANY)

    execute_process(
        COMMAND sudo env DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends
            libasound2-dev
            libjack-jackd2-dev
            libfreetype6-dev
            libfontconfig1-dev
            libx11-dev
            libxcomposite-dev
            libxcursor-dev
            libxext-dev
            libxinerama-dev
            libxrandr-dev
            libxrender-dev
            libxi-dev
            libglu1-mesa-dev
            mesa-common-dev
            libgl1-mesa-dev
            libegl-dev
            libcurl4-openssl-dev
            libgtk-3-dev
            libwebkit2gtk-4.1-dev
        COMMAND_ERROR_IS_FATAL ANY)
endif()
