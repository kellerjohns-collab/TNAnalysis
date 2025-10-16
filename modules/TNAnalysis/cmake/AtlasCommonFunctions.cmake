# Copyright (C) 2002-2021 CERN for the benefit of the ATLAS collaboration
#
# This function is used by the code to get the "compiler portion"
# of the platform name. E.g. for GCC 4.9.2, return "gcc49". In case
# the compiler and version are not understood, the functions returns
# a false value in its second argument.
#
# Usage: atlas_compiler_id( _cmp _isValid )
#
function( atlas_compiler_id compiler isValid )

  # Translate the compiler ID:
  set( _prefix )
  if( "${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU" )
    set( _prefix "gcc" )
  elseif( "${CMAKE_CXX_COMPILER_ID}" MATCHES "Clang" )
    set( _prefix "clang" )
  elseif( "${CMAKE_CXX_COMPILER_ID}" MATCHES "Intel" )
    set( _prefix "icc" )
  else()
    set( ${compiler} "unknown" PARENT_SCOPE )
    set( ${isValid} FALSE PARENT_SCOPE )
    return()
  endif()

  # Translate the compiler version. Handle GCC >=7 and Clang >=4 in special
  # ways. Only taking the major version number for those compilers.
  set( _version )
  if( CMAKE_CXX_COMPILER_VERSION MATCHES "^([0-9]+).([0-9]+).*"
        AND ( NOT ( ( ( "${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU" ) AND
              ( "${CMAKE_CXX_COMPILER_VERSION}" VERSION_GREATER_EQUAL "7" ) ) OR
           ( ( "${CMAKE_CXX_COMPILER_ID}" MATCHES "Clang" ) AND
              ( "${CMAKE_CXX_COMPILER_VERSION}" VERSION_GREATER_EQUAL "4" ) ) ) ) )
    set( _version "${CMAKE_MATCH_1}${CMAKE_MATCH_2}" )
  elseif( CMAKE_CXX_COMPILER_VERSION MATCHES "^([0-9]+).*" )
    set( _version "${CMAKE_MATCH_1}" )
  endif()

  # Set the return variables:
  set( ${compiler} "${_prefix}${_version}" PARENT_SCOPE )
  set( ${isValid} TRUE PARENT_SCOPE )

endfunction( atlas_compiler_id )


# This function is used to get a compact OS designation for the platform
# name. Like "slc6", "mac1010" or "ubuntu1604".
#
# Usage: atlas_os_id( _os _isValid )
#
function( atlas_os_id os isValid )

   # Return cached result if possible:
   if ( ATLAS_OS_ID )
      set( "${os}" ${ATLAS_OS_ID} PARENT_SCOPE )
      set( "${isValid}" TRUE PARENT_SCOPE )
      return()
   endif()

   # Reset the result variable as a start.
   set( _name )

   if( APPLE )
      # Set a default version in case the following should not work:
      set( _name "mac1010" )
      # Get the MacOS X version number from the command line:
      execute_process( COMMAND sw_vers -productVersion
         TIMEOUT 30
         OUTPUT_VARIABLE _atlasMacVers
         OUTPUT_STRIP_TRAILING_WHITESPACE )
      # Parse the variable, which should be in the form "X.Y.Z", or
      # possibly just "X.Y":
      if( _atlasMacVers MATCHES "^([0-9]+).([0-9]+)" )
         set( _name "mac${CMAKE_MATCH_1}${CMAKE_MATCH_2}" )
      else()
         message( WARNING "MacOS version (${_atlasMacVers}) not parseable" )
         set( "${os}" "unknown" PARENT_SCOPE )
         set( "${isValid}" FALSE PARENT_SCOPE )
         return()
      endif()
   elseif( UNIX )
      # Check if lsb_release is available.
      find_program( LSB_RELEASE_EXECUTABLE NAMES "lsb_release" )
      mark_as_advanced( LSB_RELEASE_EXECUTABLE )
      # Check if /etc/os-release is available, and read it if it is.
      set( _osReleaseContent )
      if( EXISTS "/etc/os-release" )
         file( STRINGS "/etc/os-release" _osReleaseContent )
      endif()
      # Get the linux release ID and version number.
      if( LSB_RELEASE_EXECUTABLE )
         # If lsb_release is available, use that.
         execute_process( COMMAND "${LSB_RELEASE_EXECUTABLE}" "-i"
            TIMEOUT 30
            OUTPUT_VARIABLE _atlasLinuxId )
         string( REPLACE "Distributor ID:" "" _atlasLinuxId "${_atlasLinuxId}" )
         string( STRIP "${_atlasLinuxId}" _atlasLinuxId )
         execute_process( COMMAND "${LSB_RELEASE_EXECUTABLE}" "-r"
            TIMEOUT 30
            OUTPUT_VARIABLE _atlasLinuxVers )
         string( REPLACE "Release:" "" _atlasLinuxVers "${_atlasLinuxVers}" )
         string( STRIP "${_atlasLinuxVers}" _atlasLinuxVers )
      elseif( NOT "${_osReleaseContent}" STREQUAL "" )
         # If /etc/os-release is available, use that.
         foreach( _osReleaseLine ${_osReleaseContent} )
            if( "${_osReleaseLine}" MATCHES "^ID=\"?([^\"]*)\"?" )
               set( _atlasLinuxId "${CMAKE_MATCH_1}" )
               continue()
            elseif( "${_osReleaseLine}" MATCHES "^VERSION_ID=\"?([^\"]*)\"?" )
               set( _atlasLinuxVers "${CMAKE_MATCH_1}" )
               continue()
            endif()
         endforeach()
      else()
         # If nothing is available, give up.
         set( "${os}" "unknown" PARENT_SCOPE )
         set( "${isValid}" FALSE PARENT_SCOPE )
         return()
      endif()
      # Translate it to a shorthand according to our own naming:
      set( _linuxShort )
      if( _atlasLinuxId MATCHES "Scientific" )
         set( _linuxShort "slc" )
      elseif( ( _atlasLinuxId MATCHES "Ubuntu" ) OR
              ( _atlasLinuxId MATCHES "ubuntu" ) )
         set( _linuxShort "ubuntu" )
      elseif( ( _atlasLinuxId MATCHES "CentOS" ) OR
              ( _atlasLinuxId MATCHES "centos" ) OR
              ( _atlasLinuxId MATCHES "RedHat" ) OR
              ( _atlasLinuxId MATCHES "rhel" ) OR
              ( _atlasLinuxId MATCHES "almalinux" ) )
         # Up until version 7.X, these are called "centos" across the board.
         # Starting from version 8, they are called "el" (Enterprise Linux).
         if( _atlasLinuxVers VERSION_LESS "8" )
            set( _linuxShort "centos" )
         else()
            set( _linuxShort "el" )
         endif()
      elseif( ( _atlasLinuxId MATCHES "Debian" ) OR
              ( _atlasLinuxId MATCHES "debian" ) )
         set( _linuxShort "debian" )
      elseif( ( _atlasLinuxId MATCHES "SUSE" ) OR
              ( _atlasLinuxId MATCHES "suse" ) )
         set( _linuxShort "suse" )
      elseif( _atlasLinuxId MATCHES "Fedora" )
         set( _linuxShort "fedora" )
      elseif( _atlasLinuxId MATCHES "Gentoo" )
         set( _linuxShort "gentoo" )
      else()
         message( WARNING
            "ATLAS Linux flavour (${_atlasLinuxId}) not recognised" )
         set( _linuxShort "linux" )
      endif()
      # Combine the flavour and version.
      if( _atlasLinuxVers MATCHES "([0-9]+)\\.([0-9]+)" )
         if( ( "${_linuxShort}" STREQUAL "ubuntu" ) OR
               ( "${_linuxShort}" STREQUAL "suse" ) )
           # For Ubuntu and SUSE include the minor version number as well.
           set( _name "${_linuxShort}${CMAKE_MATCH_1}${CMAKE_MATCH_2}" )
         else()
            # For other Linux flavours use only the major version number.
            set( _name "${_linuxShort}${CMAKE_MATCH_1}" )
         endif()
      elseif(_atlasLinuxVers MATCHES "([0-9]+)" )
         set( _name "${_linuxShort}${CMAKE_MATCH_1}" )
      else()
         message( WARNING
            "ATLAS Linux version (${_atlasLinuxVers}) not parseable" )
         set( "${os}" "unknown" PARENT_SCOPE )
         set( "${isValid}" FALSE PARENT_SCOPE )
         return()
      endif()
   else()
      set( "${os}" "unknown" PARENT_SCOPE )
      set( "${isValid}" FALSE PARENT_SCOPE )
      return()
   endif()

   # Set and cache the return values:
   set( ATLAS_OS_ID "${_name}" CACHE INTERNAL "Compact platform name" )
   set( "${os}" ${_name} PARENT_SCOPE )
   set( "${isValid}" TRUE PARENT_SCOPE )

endfunction( atlas_os_id )


# This function is used internally to construct a platform name for a
# project. Something like: "x86_64-slc6-gcc48-opt".
#
# Usage: atlas_platform_id( _platform )
#
function( atlas_platform_id platform )

  # Get the OS's name:
  atlas_os_id( _os _valid )
  if( NOT _valid )
    set( ${platform} "generic" PARENT_SCOPE )
    return()
  endif()

  # Get the compiler name:
  atlas_compiler_id( _cmp _valid )
  if( NOT _valid )
    set( ${platform} "generic" PARENT_SCOPE )
    return()
  endif()

  # Construct the postfix of the platform name:
  if( CMAKE_BUILD_TYPE STREQUAL "Debug" )
    set( _postfix "dbg" )
  else()
    set( _postfix "opt" )
  endif()

  # Set the platform return value:
  set( ${platform} "${CMAKE_SYSTEM_PROCESSOR}-${_os}-${_cmp}-${_postfix}"
    PARENT_SCOPE )

endfunction( atlas_platform_id )


# Helper macro setting up installation targets. Not for use outside of this
# file.
#
macro( _atlas_create_install_target tgtName )

   if( NOT TARGET ${tgtName} )
      add_custom_target( ${tgtName} ALL SOURCES
         $<TARGET_PROPERTY:${tgtName},INSTALLED_FILES> )
   endif()

endmacro( _atlas_create_install_target )


# Function used internally to describe to IDEs how they should group source
# files of libraries and executables in their interface.
#
# Usage: atlas_group_source_files( ${_sources} )
#
function( atlas_group_source_files )

   # Collect all the passed file names:
   cmake_parse_arguments( ARG "" "" "" ${ARGN} )

   # Loop over all of them:
   foreach( f ${ARG_UNPARSED_ARGUMENTS} )
      # Ignore absolute path names. Like dictionary source files. Those should
      # just show up outside of any group.
      if( NOT IS_ABSOLUTE "${f}" )
         # Get the file's path:
         get_filename_component( _path "${f}" PATH )
         # Replace the forward slashes with double backward slashes:
         string( REPLACE "/" "\\\\" _group "${_path}" )
         # Put the file into the right group:
         source_group( "${_group}" FILES "${f}" )
      endif()
   endforeach()

endfunction( atlas_group_source_files )
