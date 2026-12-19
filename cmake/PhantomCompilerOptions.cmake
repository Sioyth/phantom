# Applies Phantom's warning level and common definitions to a target.
# Third-party code is deliberately left out so its warnings don't drown ours.
function(phantom_set_compiler_options target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8 /MP)
        if(PHANTOM_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
        if(PHANTOM_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE -Werror)
        endif()
    endif()

    if(PHANTOM_ENABLE_SANITIZERS AND NOT MSVC)
        target_compile_options(${target} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(${target} PUBLIC -fsanitize=address,undefined)
    endif()

    target_compile_definitions(${target} PRIVATE
        $<$<CONFIG:Debug>:PH_DEBUG>
        $<$<CONFIG:Release,RelWithDebInfo,MinSizeRel>:PH_RELEASE>
        $<$<PLATFORM_ID:Windows>:NOMINMAX WIN32_LEAN_AND_MEAN _CRT_SECURE_NO_WARNINGS>)
endfunction()
