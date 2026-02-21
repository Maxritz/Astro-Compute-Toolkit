cmake_minimum_required(VERSION 3.16)

add_library(astro_compute
    core/precision_control.cpp
    core/logger.cpp
    core/error.cpp
    core/config.cpp
    io/csv_loader.cpp
    io/fits_handler.cpp
    io/votable_handler.cpp
    io/hdf5_handler.cpp
    io/binary_cache.cpp
    astrometry/coordinates.cpp
    astrometry/wcs.cpp
    astrometry/proper_motion.cpp
    spatial/knn.cpp
    spatial/clustering.cpp
    spatial/density_estimation.cpp
    spatial/crossmatch.cpp
    gravity/nbody_direct.cpp
    gravity/nbody_tree.cpp
    gravity/orbit_integration.cpp
    gravity/post_newtonian.cpp
    gravity/energy_conservation.cpp
    hydro/sph_kernel.cpp
    hydro/sph_density.cpp
    hydro/sph_force.cpp
    hydro/grid_hydro.cpp
    hydro/riemann_solvers.cpp
    hydro/mhd.cpp
    radiation/rt_montecarlo.cpp
    radiation/photoionization.cpp
    radiation/line_transfer.cpp
    signal/fft.cpp
    signal/periodogram.cpp
    signal/correlation.cpp
    signal/filtering.cpp
    signal/wavelets.cpp
    imaging/radio_imaging.cpp
    imaging/image_subtract.cpp
    imaging/deconvolution.cpp
    imaging/photometry.cpp
    imaging/calibration.cpp
    spherical/healpix.cpp
    spherical/spherical_harmonics.cpp
    spherical/angular_power.cpp
    nuclear/reaction_network.cpp
    nuclear/nuclear_rates.cpp
    nuclear/neutrino_transport.cpp
    gr/gw_waveforms.cpp
    gr/bssn_solver.cpp
    data_quality/imputation_knn.cpp
    data_quality/outlier_detection.cpp
    data_quality/quality_metrics.cpp
    ml/classifier.cpp
    ml/onnx_inference.cpp
    ml/feature_extraction.cpp
    visualization/catalog_viewer.cpp
    visualization/plot_2d.cpp
    visualization/plot_3d.cpp
    pipeline/workflow.cpp
    pipeline/task_scheduler.cpp
    pipeline/cache_manager.cpp
    distributed/mpi_backend.cpp
    backends/cpu_fallback.cpp
    backends/vulkan_rt.cpp
    domains/stellar_populations.cpp
    domains/exoplanet_detection.cpp
    domains/cluster_dynamics.cpp
    domains/galaxy_evolution.cpp
    domains/cosmology.cpp
    domains/solar_system.cpp
    domains/transient_astronomy.cpp
)

target_include_directories(astro_compute PUBLIC
    ${CMAKE_SOURCE_DIR}/../include
)

# ensure M_PI and related constants are defined on MSVC
target_compile_definitions(astro_compute PUBLIC _USE_MATH_DEFINES)

# optionally detect third-party libraries; stubs exist if not found
find_package(CFITSIO QUIET)
if(CFITSIO_FOUND)
    target_compile_definitions(astro_compute PRIVATE ASTRO_HAVE_CFITSIO)
    target_include_directories(astro_compute PRIVATE ${CFITSIO_INCLUDE_DIRS})
    target_link_libraries(astro_compute PRIVATE ${CFITSIO_LIBRARIES})
endif()
find_package(LibXml2 QUIET)
if(LIBXML2_FOUND)
    target_compile_definitions(astro_compute PRIVATE ASTRO_HAVE_LIBXML2)
    target_include_directories(astro_compute PRIVATE ${LIBXML2_INCLUDE_DIRS})
    target_link_libraries(astro_compute PRIVATE ${LIBXML2_LIBRARIES})
endif()
find_package(HDF5 COMPONENTS CXX QUIET)
if(HDF5_FOUND)
    target_compile_definitions(astro_compute PRIVATE ASTRO_HAVE_HDF5)
    target_include_directories(astro_compute PRIVATE ${HDF5_INCLUDE_DIRS})
    target_link_libraries(astro_compute PRIVATE ${HDF5_CXX_LIBRARIES})
endif()

if(ENABLE_MPI)
    find_package(MPI REQUIRED)
    target_compile_definitions(astro_compute PRIVATE HAS_MPI)
    target_link_libraries(astro_compute PUBLIC MPI::MPI_C)
endif()

add_executable(spatial_query
    tools/spatial_query.cpp
)
add_executable(crossmatch_catalogs
    tools/crossmatch_catalogs.cpp
)
add_executable(stellar_neighborhood
    tools/stellar_neighborhood.cpp
)
add_executable(nbody_sim
    tools/nbody_sim.cpp
)
add_executable(orbit_integrate
    tools/orbit_integrate.cpp
)
add_executable(sph_sim
    tools/sph_sim.cpp
)
add_executable(radio_image
    tools/radio_image.cpp
)
add_executable(light_curve_analyze
    tools/light_curve_analyze.cpp
)
add_executable(image_subtract_tool
    tools/image_subtract_tool.cpp
)
add_executable(transient_detect
    tools/transient_detect.cpp
)
add_executable(cmb_power_spectrum
    tools/cmb_power_spectrum.cpp
)
add_executable(gw_match_filter
    tools/gw_match_filter.cpp
)
add_executable(catalog_viewer
    tools/catalog_viewer.cpp
)
add_executable(benchmark
    tools/benchmark.cpp
)

foreach(tgt spatial_query crossmatch_catalogs stellar_neighborhood nbody_sim orbit_integrate sph_sim radio_image light_curve_analyze image_subtract_tool transient_detect cmb_power_spectrum gw_match_filter catalog_viewer benchmark)
    target_link_libraries(${tgt} PRIVATE astro_compute)
    target_compile_features(${tgt} PUBLIC cxx_std_20)
endforeach()

# library compile features
target_compile_features(astro_compute PUBLIC cxx_std_20)

# tests
if(BUILD_TESTING)
    # top-level test directory is outside src
    add_executable(test_knn ../test/unit/test_knn.cpp)
    add_executable(test_orbit ../test/unit/test_orbit.cpp)
    add_executable(test_io ../test/unit/test_io.cpp)
    add_executable(test_astrometry ../test/unit/test_astrometry.cpp)
    add_executable(test_domains ../test/unit/test_domains.cpp)
    target_link_libraries(test_knn PRIVATE astro_compute)
    target_link_libraries(test_orbit PRIVATE astro_compute)
    target_link_libraries(test_io PRIVATE astro_compute)
    target_link_libraries(test_astrometry PRIVATE astro_compute)
    target_link_libraries(test_domains PRIVATE astro_compute)
    add_test(NAME knn COMMAND test_knn)
    add_test(NAME orbit COMMAND test_orbit)
    add_test(NAME io COMMAND test_io)
    add_test(NAME astrometry COMMAND test_astrometry)
    add_test(NAME domains COMMAND test_domains)
endif()
target_compile_features(spatial_query PUBLIC cxx_std_20)
