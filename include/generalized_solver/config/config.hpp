#ifndef CONFIG_HPP
#define CONFIG_HPP

#include "generalized_solver/enums/enums.hpp"
#include <string>
#include <map>

class Configuration {
    private:

    protected:

    public:
        /* -------------------- Problem Definition -------------------- */
        // Indicates if problem is CEM, CFD, MHD, or GRMHD,
        // as well as the dimension of the problem.
        const SOLVER_TYPE solver_type;

        // Indicates whether to provide in-depth output of results through
        // coverage of "testing" loops throughout the code, which provide
        // insight on regular potential problem points of computation.
        const bool testing;

        // Numerical method to be used for solving the governing equations.
        const METHOD method;

        // Domain geometry.
        // Current implementation allows for cartesian, cylindrical,
        // and spherical geometries.
        const GEOMETRY geometry;

        // Boundary conditions
        const BOUNDARY_CONDITIONS boundary_conditions;

        // Units to be used in solving the problem.
        // Ex.: Standard International Units (SI_UNITS).
        const UNITS units;


        /* -------------------- Numerical methods -------------------- */
        // Type of spatial reconstruction scheme.
        const RECONSTRUCTION_SCHEME reconstruction_scheme;

        // Order of spatial reconstruction.
        const ORDER reconstruction_order;

        // Slope limiter to be used in spatial reconstruction, where relevant.
        const LIMITER limiter;

        // Numerical flux solver to be used in finite volume methods.
        const FLUX_SOLVER flux_solver;


        /* -------------------- Domain Size and Resolution -------------------- */
        // x1: x or r, depending on geometry
        const double x1_min;
        const double x1_max;
        const int n_x1;
        // x2: y or theta, depending on geometry
        const double x2_min;
        const double x2_max;
        const int n_x2;
        // x3: z or phi, depending on geometry
        const double x3_min;
        const double x3_max;
        const int n_x3;

        // Number of ghost cells for each boundary.
        // Note: n_ghost_x2 is not relevant for cylindrical geometries, and 
        // n_ghost_2 and n_ghost_x3 are not relevant for spherical geometries,
        // but they still required parameters in the configuration file.
        const int n_ghost_x1;
        const int n_ghost_x2;
        const int n_ghost_x3;


        /* -------------------- Time Stepping Parameters -------------------- */
        // Maximum number of allowable iterations of main loop.
        const int max_iter;

        // Maximum desired time for the simulation to run, in base time unit
        // specified (e.g.: seconds, for SI units).
        // Note that this is the time simulated, not the wall time.
        const double max_duration;

        // Number of Runge-Kutta steps.
        const int n_rk_steps;

        // CFL number for time step calculation, where relevant.
        const double cfl;


        Configuration(
            SOLVER_TYPE solver_type, bool testing, METHOD method,
            GEOMETRY geometry, BOUNDARY_CONDITIONS boundary_conditions, UNITS units, 
            RECONSTRUCTION_SCHEME reconstruction_scheme, ORDER reconstruction_order,
            LIMITER limiter, FLUX_SOLVER flux_solver,
            double x1_min, double x1_max, int n_x1,
            double x2_min, double x2_max, int n_x2,
            double x3_min, double x3_max, int n_x3,
            int n_ghost_x1, int n_ghost_x2, int n_ghost_x3,
            int max_iter, double max_duration, int n_rk_steps, double cfl
        )
        : solver_type(solver_type), testing(testing), method(method),
          geometry(geometry), boundary_conditions(boundary_conditions), units(units),
          reconstruction_scheme(reconstruction_scheme), reconstruction_order(reconstruction_order),
          limiter(limiter), flux_solver(flux_solver),
          x1_min(x1_min), x1_max(x1_max), n_x1(n_x1),
          x2_min(x2_min), x2_max(x2_max), n_x2(n_x2),
          x3_min(x3_min), x3_max(x3_max), n_x3(n_x3),
          n_ghost_x1(n_ghost_x1), n_ghost_x2(n_ghost_x2), n_ghost_x3(n_ghost_x3),
          max_iter(max_iter), max_duration(max_duration), n_rk_steps(n_rk_steps), cfl(cfl)
        {}

        std::string toString() const;

        void writeConfigToFile(const std::string &file_name) const;

};

std::map<std::string, std::string> parseConfigFile(const std::string &file_name);

Configuration loadConfigFromFile(const std::string &filename);

#endif // CONFIG_HPP