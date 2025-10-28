#include "generalized_solver/config/config.hpp"
#include "generalized_solver/globals/globals.hpp"

#include <iostream>
#include <filesystem>
#ifdef _OPENMP
    #include <omp.h>
#endif
#ifdef USE_MPI
    #include <mpi.h>
#endif


int main() {






    try {
        std::filesystem::path current_directory = std::filesystem::current_path();
        std::filesystem::path config_file_name = current_directory / "../configurations/configuration_1.txt";
        std::filesystem::path output_file_name = current_directory / "../output/output_config.txt";
        // Print the selected configuration file and path
        std::cout << "Configuration File: " << config_file_name.string() << std::endl;

        Configuration config = loadConfigFromFile(config_file_name.string());
        std::cout << config.toString() << std::endl;
        config.writeConfigToFile(output_file_name.string());

    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Error getting current working directory: " << e.what() << std::endl;
        return 1;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 2;
    }

    #pragma omp parallel num_threads(4)
    {
        int thread_id = omp_get_thread_num();
        int num_threads = omp_get_num_threads();
        #pragma omp critical
        {
            std::cout << "Hello from thread " << thread_id << " out of " << num_threads << " threads." << std::endl;
        }
    }

    return 0;

}