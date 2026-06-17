#----------------------------------------------------------------------------
# Setup the project
cmake_minimum_required(VERSION 2.6 FATAL_ERROR)
project(LNGSNeutronDetector)

#-------------------------------
# Setting some C++ standards
set(CMAKE_CXX_COMPILER g++)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#----------------------------------------------------------
# Lines below establish the structure under build directory
# Following up with Darwin convention
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "lib")
set(INSTALL_BIN_DIR "${CMAKE_INSTALL_PREFIX}/bin" CACHE PATH "Installation directory for executables")
set(INSTALL_LIB_DIR "${CMAKE_INSTALL_PREFIX}/lib" CACHE PATH "Installation directory for libraries")
set(INSTALL_INC_DIR "${CMAKE_INSTALL_PREFIX}/include" CACHE PATH "Installation directory for headers")
set(EXECUTABLE_OUTPUT_PATH "bin")
set(CMAKE_MACOSX_RPATH 1)

#----------------------------------------------------------------------------
# Find Geant4 package, activating all available UI and Vis drivers by default
# You can set WITH_GEANT4_UIVIS to OFF via the command line or ccmake/cmake-gui
# to build a batch mode only executable
#
option(WITH_GEANT4_UIVIS "Build example with Geant4 UI and Vis drivers" ON)
if(WITH_GEANT4_UIVIS)
  find_package(Geant4 REQUIRED ui_all vis_all)
else()
  find_package(Geant4 REQUIRED)
endif()

#----------------------------
#Find ROOT (required package)
#
list(APPEND CMAKE_PREFIX_PATH $ENV{ROOTSYS})
find_package(ROOT REQUIRED COMPONENTS MathCore RIO Hist Tree Net)
include(${ROOT_USE_FILE})

include_directories(${CMAKE_SOURCE_DIR} ${ROOT_INCLUDE_DIRS})
#----------------------------------------------------------------------------
# Setup Geant4 include directories and compile definitions
# Setup include directory for this project
add_definitions(${ROOT_CXX_FLAGS})

include(${Geant4_USE_FILE})
include_directories(${PROJECT_SOURCE_DIR}/include
                    ${Geant4_INCLUDE_DIR}
                    ${ROOT_INCLUDE_DIR})

#----------------------------------------------------------------------------
# Setup Geant4 include directories and compile definitions
# Setup include directory for this project
#
#include(${Geant4_USE_FILE})
#include_directories(${PROJECT_SOURCE_DIR}/include)


#----------------------------------------------------------------------------
# Locate sources and headers for this project
# NB: headers are included so they will show up in IDEs
#
file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)
file(GLOB headers ${PROJECT_SOURCE_DIR}/include/*.hh)

#----------------------------------------------------------------------------
# Create shared library
#
add_library(LNGSNeutronDetectorShared SHARED ${sources} ${headers})
target_link_libraries(LNGSNeutronDetectorShared ${Geant4_LIBRARIES})
target_link_libraries(LNGSNeutronDetectorShared ${ROOT_LIBRARIES})
#----------------------------------------------------------------------------
# Add the executable, and link it to the Geant4 libraries
#
add_executable(LNGSNeutronDetector LNGSNeutronDetector.cc ${headers})
target_link_libraries(LNGSNeutronDetector LNGSNeutronDetectorShared)
target_link_libraries(LNGSNeutronDetector ${Geant4_LIBRARIES})
target_link_libraries(LNGSNeutronDetector ${ROOT_LIBRARIES})


#----------------------------------------------------------------------------
# Add the executable, and link it to the Geant4 libraries
#
#add_executable(LNGSNeutronDetector LNGSNeutronDetector.cc ${sources} ${headers})
#target_link_libraries(LNGSNeutronDetector ${Geant4_LIBRARIES})

#----------------------------------------------------------------------------
# Copy all scripts to the build directory, i.e. the directory in which we
# build LNGSNeutronDetector. This is so that we can run the executable directly because it
# relies on these scripts being in the current working directory.
#
set(LNGSNEUTRONDETECTOR_SCRIPTS
  macros/vis.mac
  macros/visAlternative.mac
  macros/geantino_run.mac
  macros/geantino_run_volume.mac
  macros/preRun.mac
  macros/preRunBatch.mac
  macros/neutron_run.mac
  macros/AmBe_Ito_neutron_run.mac
  macros/neutron_run_volume.mac
  macros/Cf252_neutron_run.mac
  macros/Cf252_neutron_run_cos.mac
  macros/Cf252_neutron_shooting_straight.mac
  macros/LNGSgamma_sphere.mac
  macros/LNGSgamma_sphere_cos.mac
  macros/optPhoton_run_volume.mac
  macros/optPhoton_run.mac
  macros/GammaSources.mac
  macros/GammaSourcesBatch.mac
  macros/thermalNeutron_run_GdFoil.mac
  macros/AmBeSource.mac
  macros/spectra/Cf252_NeutronISOSpectrum.dat
  macros/spectra/Cf252_NeutronISOSpectrum2.dat
  macros/spectra/Cf252_NeutronISOSpectrum3.dat
  macros/spectra/Cf252_NeutronISOSpectrum_1MeVCutoff.dat
  macros/spectra/LNGSRockGammaSpectrumKeV.dat
  macros/spectra/LNGSRockGammaSpectrumMeV.dat
  macros/spectra/LNGSRockGammaSpectrumKeV2.dat
  macros/spectra/LNGSRockGammaSpectrumMeV2.dat
  jobSubmission/slurmJob.sh
  jobSubmission/slurmJobBatch.sh
  jobSubmission/haddROOT.sh
  jobSubmission/wrapper.sh
  jobSubmission/mainWrapper.sh
  generator/AmBe_SOURCES4A_n0_neutronCDF.dat
  generator/AmBe_SOURCES4A_n1_neutronCDF.dat
  generator/AmBe_SOURCES4A_n2_neutronCDF.dat
  generator/AmBe_SOURCES4A_n0_neutronEnergy.dat
  generator/AmBe_SOURCES4A_n1_neutronEnergy.dat
  generator/AmBe_SOURCES4A_n2_neutronEnergy.dat  
  )

foreach(_script ${LNGSNEUTRONDETECTOR_SCRIPTS})
  configure_file(
    ${PROJECT_SOURCE_DIR}/${_script}
    ${PROJECT_BINARY_DIR}/${_script}
    COPYONLY
    )
endforeach()

#----------------------------------------------------------------------------
# For internal Geant4 use - but has no effect if you build this
# example standalone
#
#add_custom_target(LNGSNeutronDetector DEPENDS LNGSNeutronDetector)

#----------------------------------------------------------------------------
# Install the executable to 'bin' directory under CMAKE_INSTALL_PREFIX
#
install(TARGETS LNGSNeutronDetector DESTINATION bin)

