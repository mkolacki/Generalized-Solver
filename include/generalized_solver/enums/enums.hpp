#ifndef ENUMS_HPP
#define ENUMS_HPP

#include <string>
#include <stdexcept>


// Enums for various configuration options

/**
 * @brief Enumeration of solver types for different physics and dimensions.
 * 
 * CEM: Computational Electromagnetics
 * 
 * CFD: Computational Fluid Dynamics
 * 
 * MHD: Magnetohydrodynamics
 * 
 * GRMHD: General Relativistic Magnetohydrodynamics
 * 
 * Each type is further specified by the dimensionality (1D, 2D, 3D).
 */
enum class SOLVER_TYPE {
    CEM_1D,
    CEM_2D,
    CEM_3D,
    CFD_1D,
    CFD_2D,
    CFD_3D,
    MHD_1D,
    MHD_2D,
    MHD_3D,
    GRMHD_1D,
    GRMHD_2D,
    GRMHD_3D
};


/**
 * @brief Enumeration of numerical methods for solving the governing equations.
 * 
 * FINITE_DIFFERENCE: Finite Difference Method
 * 
 * FINITE_VOLUME: Finite Volume Method
 * 
 * FINITE_ELEMENT: Finite Element Method
 */
enum class METHOD {
    FINITE_DIFFERENCE,
    FINITE_VOLUME,
    FINITE_ELEMENT
};


/**
 * @brief Enumeration of geometric configurations for the simulation domain.
 * 
 * CARTESIAN: Standard Cartesian coordinates (x, y, z)
 * 
 * CYLINDRICAL: Cylindrical coordinates (r, theta, z)
 * 
 * SPHERICAL: Spherical coordinates (r, theta, phi)
 */
enum class GEOMETRY {
    CARTESIAN,
    CYLINDRICAL,
    SPHERICAL
};


/**
 * @brief Enumeration of boundary condition types for the simulation domain.
 * 
 * PERIODIC: Values wrap around at the domain boundaries.
 * 
 * OUTFLOW: Values at the boundary are set to allow free outflow (zero-gradient).
 * 
 * REFLECTIVE: Values at the boundary reflect back into the domain.
 */
enum class BOUNDARY_CONDITIONS {
    PERIODIC,
    OUTFLOW,
    REFLECTIVE
};


/**
 * @brief Enumeration of units used throughout the simulation.
 * 
 * SI_UNITS: Standard International Units (kg, m, s, etc.)
 * 
 * GEOMETERS: Geometers Units, generally for use with GRMHD problems. (E.g.: G = M = c = 1)
 */
enum class UNITS {
    SI_UNITS,
    GEOMETERS
};


/**
 * @brief Enumeration of spatial reconstruction schemes for computing cell 
 * interface values.
 * 
 * FORWARD:
 * Forward difference scheme. Best for problems with a direction of flow in the
 * positive coordinate directions.
 * 
 * BACKWARD:
 * Backward difference scheme. Best for problems with a direction of flow in 
 * the negative coordinate directions.
 * 
 * CENTRAL:
 * Central difference scheme. Best for problems with symmetric flow or no 
 * preferred direction.
 * 
 * WENO:
 * Weighted Essentially Non-Oscillatory scheme.
 * 
 * @note LIMITERS are not used with WENO, as WENO has its own built-in limiting.
 * Currently, WENO is implemented only for 5th order reconstruction.
 */
enum class RECONSTRUCTION_SCHEME {
    FORWARD,
    BACKWARD,
    CENTRAL,
    WENO
};


/**
 * @brief Enumeration of spatial reconstruction orders.
 * 
 * ZEROTH: Piecewise constant (1 value per cell)
 * 
 * FIRST: Piecewise linear (2 values per cell)
 * 
 * SECOND: Piecewise quadratic (3 values per cell)
 * 
 * THIRD: Piecewise cubic (4 values per cell)
 * 
 * FOURTH: Piecewise quartic (5 values per cell)
 * 
 * FIFTH: Piecewise quintic (6 values per cell)
 * 
 * SIXTH: Piecewise sextic (7 values per cell)
 * 
 * SEVENTH: Piecewise septic (8 values per cell)
 * 
 * EIGHTH: Piecewise octic (9 values per cell)
 * 
 * @note Higher order reconstructions generally provide better accuracy and
 * resolution of features, but at increased computational cost and potential
 * stability issues. Orders above FIRST typically require the use of a limiter
 * to prevent non-physical oscillations near discontinuities.
 * 
 * Order must be greater than 1 to use a limiter.
 */
enum class ORDER {
    ZEROTH = 0,
    FIRST = 1,
    SECOND = 2,
    THIRD = 3,
    FOURTH = 4,
    FIFTH = 5,
    SIXTH = 6,
    SEVENTH = 7,
    EIGHTH = 8
};


/**
 * @brief Enumeration of flux/slope limiters to apply during reconstruction.
 * 
 * NONE: No limiter applied.
 * 
 * MINMOD: Minmod limiter, which is very diffusive but stable.
 * 
 * SUPERBEE: Superbee limiter, which is less diffusive and sharper than Minmod.
 * 
 * VAN_ALBADA: Van Albada limiter, which provides a good balance between
 * diffusion and sharpness.
 * 
 * VAN_LEER: Van Leer limiter, which is smooth and less diffusive than Minmod.
 */
enum class LIMITER {
    NONE,
    MINMOD,
    SUPERBEE,
    VAN_ALBADA,
    VAN_LEER
};


/**
 * @brief Enumeration of numerical flux solvers for Riemann problems at cell
 * interfaces.
 * 
 * LAX_FRIEDRICHS: Lax-Friedrichs flux solver, which is simple and robust but
 * quite diffusive.
 * 
 * ROE: Roe's approximate Riemann solver, which is more accurate and less
 * diffusive than Lax-Friedrichs, but can produce non-physical states in some
 * situations.
 * 
 * HLL: Harten-Lax-van Leer (HLL) flux solver, which is a good compromise between
 * accuracy and robustness.
 * 
 * HLLC: Harten-Lax-van Leer-Contact (HLLC) flux solver, which extends HLL to
 * better capture contact discontinuities.
 */
enum class FLUX_SOLVER {
    LAX_FRIEDRICHS,
    ROE,
    HLL,
    HLLC
};


// Helper functions to convert enums to strings.
// Used primarily for writing configuration details to output files.
std::string enumToString(SOLVER_TYPE& t);

std::string enumToString(METHOD& t);

std::string enumToString(GEOMETRY& t);

std::string enumToString(BOUNDARY_CONDITIONS& t);

std::string enumToString(UNITS& t);

std::string enumToString(RECONSTRUCTION_SCHEME& t);

std::string enumToString(ORDER& t);

std::string enumToString(LIMITER& t);

std::string enumToString(FLUX_SOLVER& t);


// Helper functions to parse strings to enums.
// Used primarily for reading configuration details from input files.
SOLVER_TYPE parseSolverType(const std::string& s);

METHOD parseMethod(const std::string& s);

GEOMETRY parseGeometry(const std::string& s);

BOUNDARY_CONDITIONS parseBoundaryCondition(const std::string& s);

UNITS parseUnitsType(const std::string& s);

RECONSTRUCTION_SCHEME parseReconstructionScheme(const std::string& s);

ORDER parseOrder(const std::string& s);

LIMITER parseLimiter(const std::string& s);

FLUX_SOLVER parseFluxSolver(const std::string& s);

bool parseBool(const std::string& s);

#endif // ENUMS_HPP