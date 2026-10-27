include("A:/School/Vizualisation and Simulation/Comps/ViSM_Comp2/build/Clone_of_Desktop_Qt_6_9_3_MSVC2022_64bit-Debug/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/ViSM_Comp2-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "A:/School/Vizualisation and Simulation/Comps/ViSM_Comp2/build/Clone_of_Desktop_Qt_6_9_3_MSVC2022_64bit-Debug/ViSM_Comp2.exe"
    GENERATE_QT_CONF
)
