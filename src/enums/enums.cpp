#include "generalized_solver/enums/enums.hpp"
#include "generalized_solver/utility/string_utils.hpp"


/**
 * @brief Convert a SOLVER_TYPE enum to its string representation.
 * 
 * @param t The SOLVER_TYPE enum value to convert.
 * 
 * @return std::string String representation of the enum value.
 */
std::string enumToString(SOLVER_TYPE& t) {
    switch(t) {
        case SOLVER_TYPE::CEM_1D: return "CEM_1D";
        case SOLVER_TYPE::CEM_2D: return "CEM_2D";
        case SOLVER_TYPE::CEM_3D: return "CEM_3D";
        case SOLVER_TYPE::CFD_1D: return "CFD_1D";
        case SOLVER_TYPE::CFD_2D: return "CFD_2D";
        case SOLVER_TYPE::CFD_3D: return "CFD_3D";
        case SOLVER_TYPE::MHD_1D: return "MHD_1D";
        case SOLVER_TYPE::MHD_2D: return "MHD_2D";
        case SOLVER_TYPE::MHD_3D: return "MHD_3D";
        case SOLVER_TYPE::GRMHD_1D: return "GRMHD_1D";
        case SOLVER_TYPE::GRMHD_2D: return "GRMHD_2D";
        case SOLVER_TYPE::GRMHD_3D: return "GRMHD_3D";
        default: throw std::runtime_error("Unknown SOLVER_TYPE");
    }
}


/**
 * @brief Convert a METHOD enum to its string representation.
 * 
 * @param m The METHOD enum value to convert.
 * 
 * @return std::string String representation of the enum value.
 */
std::string enumToString(METHOD& m) {
    switch(m) {
        case METHOD::FINITE_DIFFERENCE: return "FINITE_DIFFERENCE";
        case METHOD::FINITE_VOLUME: return "FINITE_VOLUME";
        case METHOD::FINITE_ELEMENT: return "FINITE_ELEMENT";
        default: throw std::runtime_error("Unknown METHOD");
    }
}


/**
 * @brief Convert a GEOMETRY enum to its string representation.
 * 
 * @param g The GEOMETRY enum value to convert.
 * 
 * @return std::string String representation of the enum value.
 */
std::string enumToString(GEOMETRY& g) {
    switch(g) {
        case GEOMETRY::CARTESIAN: return "CARTESIAN";
        case GEOMETRY::CYLINDRICAL: return "CYLINDRICAL";
        case GEOMETRY::SPHERICAL: return "SPHERICAL";
        default: throw std::runtime_error("Unknown GEOMETRY");
    }
}


/**
 * @brief Convert a BOUNDARY_CONDITIONS enum to its string representation.
 * 
 * @param b The BOUNDARY_CONDITIONS enum value to convert.
 * 
 * @return std::string String representation of the enum value.
 */
std::string enumToString(BOUNDARY_CONDITIONS& b) {
    switch(b) {
        case BOUNDARY_CONDITIONS::PERIODIC: return "PERIODIC";
        case BOUNDARY_CONDITIONS::OUTFLOW: return "OUTFLOW";
        case BOUNDARY_CONDITIONS::REFLECTIVE: return "REFLECTIVE";
        default: throw std::runtime_error("Unknown BOUNDARY_CONDITIONS");
    }
}


/**
 * @brief Convert a UNITS enum to its string representation.
 * 
 * @param u The UNITS enum value to convert.
 * 
 * @return std::string String representation of the enum value.
 */
std::string enumToString(UNITS& u) {
    switch(u) {
        case UNITS::SI_UNITS: return "SI_UNITS";
        case UNITS::GEOMETERS: return "GEOMETERS";
        default: throw std::runtime_error("Unknown UNITS");
    }
}


/**
 * @brief Convert a RECONSTRUCTION_SCHEME enum to its string representation.
 * 
 * @param r The RECONSTRUCTION_SCHEME enum value to convert.
 * 
 * @return std::string String representation of the enum value.
 */
std::string enumToString(RECONSTRUCTION_SCHEME& r) {
    switch(r) {
        case RECONSTRUCTION_SCHEME::FORWARD: return "FORWARD";
        case RECONSTRUCTION_SCHEME::BACKWARD: return "BACKWARD";
        case RECONSTRUCTION_SCHEME::CENTRAL: return "CENTRAL";
        case RECONSTRUCTION_SCHEME::WENO: return "WENO";
        default: throw std::runtime_error("Unknown RECONSTRUCTION_SCHEME");
    }
}


/**
 * @brief Convert an ORDER enum to its string representation.
 * 
 * @param o The ORDER enum value to convert.
 * 
 * @return std::string String representation of the enum value.
 */
std::string enumToString(ORDER& o) {
    switch(o) {
        case ORDER::ZEROTH: return "0";
        case ORDER::FIRST: return "1";
        case ORDER::SECOND: return "2";
        case ORDER::THIRD: return "3";
        case ORDER::FOURTH: return "4";
        case ORDER::FIFTH: return "5";
        case ORDER::SIXTH: return "6";
        case ORDER::SEVENTH: return "7";
        case ORDER::EIGHTH: return "8";
        default: throw std::runtime_error("Unknown ORDER");
    }
}


/**
 * @brief Convert a LIMITER enum to its string representation.
 * 
 * @param l The LIMITER enum value to convert.
 * 
 * @return std::string String representation of the enum value.
 */
std::string enumToString(LIMITER& l) {
    switch(l) {
        case LIMITER::NONE: return "NONE";
        case LIMITER::MINMOD: return "MINMOD";
        case LIMITER::SUPERBEE: return "SUPERBEE";
        case LIMITER::VAN_ALBADA: return "VAN_ALBADA";
        case LIMITER::VAN_LEER: return "VAN_LEER";
        default: throw std::runtime_error("Unknown LIMITER");
    }
}


/**
 * @brief Convert a FLUX_SOLVER enum to its string representation.
 * 
 * @param f The FLUX_SOLVER enum value to convert.
 * 
 * @return std::string String representation of the enum value.
 */
std::string enumToString(FLUX_SOLVER& f) {
    switch(f) {
        case FLUX_SOLVER::LAX_FRIEDRICHS: return "LAX_FRIEDRICHS";
        case FLUX_SOLVER::ROE: return "ROE";
        case FLUX_SOLVER::HLL: return "HLL";
        case FLUX_SOLVER::HLLC: return "HLLC";
        default: throw std::runtime_error("Unknown FLUX_SOLVER");
    }
}


/**
 * @brief Parse a string to obtain the corresponding SOLVER_TYPE enum value.
 * 
 * @param s The string representation of the solver type.
 * 
 * @return SOLVER_TYPE The corresponding SOLVER_TYPE enum value.
 * 
 * @throws std::runtime_error if the string does not match any known solver type.
 */
SOLVER_TYPE parseSolverType(const std::string &s) {
	if (s == "CFD_1D") return SOLVER_TYPE::CFD_1D;
	if (s == "CFD_2D") return SOLVER_TYPE::CFD_2D;
	if (s == "CFD_3D") return SOLVER_TYPE::CFD_3D;
	if (s == "MHD_1D") return SOLVER_TYPE::MHD_1D;
	if (s == "MHD_2D") return SOLVER_TYPE::MHD_2D;
	if (s == "MHD_3D") return SOLVER_TYPE::MHD_3D;
	if (s == "CEM_1D") return SOLVER_TYPE::CEM_1D;
	if (s == "CEM_2D") return SOLVER_TYPE::CEM_2D;
	if (s == "CEM_3D") return SOLVER_TYPE::CEM_3D;
	if (s == "GRMHD_1D") return SOLVER_TYPE::GRMHD_1D;
	if (s == "GRMHD_2D") return SOLVER_TYPE::GRMHD_2D;
	if (s == "GRMHD_3D") return SOLVER_TYPE::GRMHD_3D;
	throw std::runtime_error("Unknown SOLVER_TYPE: " + s);
}


/**
 * @brief Parse a string to obtain the corresponding METHOD enum value.
 * 
 * @param s The string representation of the method type.
 * 
 * @return METHOD The corresponding METHOD enum value.
 * 
 * @throws std::runtime_error if the string does not match any known method type.
 */
METHOD parseMethod(const std::string &s) {
    if (s == "FINITE_DIFFERENCE") return METHOD::FINITE_DIFFERENCE;
    if (s == "FINITE_VOLUME") return METHOD::FINITE_VOLUME;
    if (s == "FINITE_ELEMENT") return METHOD::FINITE_ELEMENT;
    throw std::runtime_error("Unknown METHOD: " + s);
}


/**
 * @brief Parse a string to obtain the corresponding GEOMETRY enum value.
 * 
 * @param s The string representation of the geometry type.
 * 
 * @return GEOMETRY The corresponding GEOMETRY enum value.
 * 
 * @throws std::runtime_error if the string does not match any known geometry type.
 */
GEOMETRY parseGeometry(const std::string &s) {
	if (s == "CARTESIAN") return GEOMETRY::CARTESIAN;
	if (s == "CYLINDRICAL") return GEOMETRY::CYLINDRICAL;
	if (s == "SPHERICAL") return GEOMETRY::SPHERICAL;
	throw std::runtime_error("Unknown GEOMETRY: " + s);
}


/**
 * @brief Parse a string to obtain the corresponding BOUNDARY_CONDITIONS enum value.
 * 
 * @param s The string representation of the boundary condition type.
 * 
 * @return BOUNDARY_CONDITIONS The corresponding BOUNDARY_CONDITIONS enum value.
 * 
 * @throws std::runtime_error if the string does not match any known boundary condition type.
 */
BOUNDARY_CONDITIONS parseBoundaryCondition(const std::string &s) {
	if (s == "PERIODIC") return BOUNDARY_CONDITIONS::PERIODIC;
	if (s == "OUTFLOW") return BOUNDARY_CONDITIONS::OUTFLOW;
	if (s == "REFLECTIVE") return BOUNDARY_CONDITIONS::REFLECTIVE;
	throw std::runtime_error("Unknown BOUNDARY_CONDITIONS: " + s);
}


/**
 * @brief Parse a string to obtain the corresponding UNITS enum value.
 * 
 * @param s The string representation of the units type.
 * 
 * @return UNITS The corresponding UNITS enum value.
 * 
 * @throws std::runtime_error if the string does not match any known units type.
 */
UNITS parseUnitsType(const std::string &s) {
    if (s == "SI_UNITS") return UNITS::SI_UNITS;
    if (s == "GEOMETERS") return UNITS::GEOMETERS;
    throw std::runtime_error("Unknown UNITS: " + s);
}


/**
 * @brief Parse a string to obtain the corresponding RECONSTRUCTION_SCHEME enum value.
 * 
 * @param s The string representation of the reconstruction scheme.
 * 
 * @return RECONSTRUCTION_SCHEME The corresponding RECONSTRUCTION_SCHEME enum value.
 * 
 * @throws std::runtime_error if the string does not match any known reconstruction scheme.
 */
RECONSTRUCTION_SCHEME parseReconstructionScheme(const std::string &s) {
    if (s == "FORWARD") return RECONSTRUCTION_SCHEME::FORWARD;
    if (s == "BACKWARD") return RECONSTRUCTION_SCHEME::BACKWARD;
    if (s == "CENTRAL") return RECONSTRUCTION_SCHEME::CENTRAL;
    if (s == "WENO") return RECONSTRUCTION_SCHEME::WENO;
    throw std::runtime_error("Unknown RECONSTRUCTION_SCHEME: " + s);
}


/**
 * @brief Parse a string to obtain the corresponding ORDER enum value.
 * 
 * @param s The string representation of the order.
 * 
 * @return ORDER The corresponding ORDER enum value.
 * 
 * @throws std::runtime_error if the string does not match any known order.
 */
ORDER parseOrder(const std::string &s) {
	if (s == "0" || s == "ZEROTH") return ORDER::ZEROTH;
	if (s == "1" || s == "FIRST") return ORDER::FIRST;
	if (s == "2" || s == "SECOND") return ORDER::SECOND;
	if (s == "3" || s == "THIRD") return ORDER::THIRD;
	if (s == "4" || s == "FOURTH") return ORDER::FOURTH;
	if (s == "5" || s == "FIFTH") return ORDER::FIFTH;
	if (s == "6" || s == "SIXTH") return ORDER::SIXTH;
	if (s == "7" || s == "SEVENTH") return ORDER::SEVENTH;
	if (s == "8" || s == "EIGHTH") return ORDER::EIGHTH;
	throw std::runtime_error("Unknown ORDER: " + s);
}


/**
 * @brief Parse a string to obtain the corresponding LIMITER enum value.
 * 
 * @param s The string representation of the limiter.
 * 
 * @return LIMITER The corresponding LIMITER enum value.
 * 
 * @throws std::runtime_error if the string does not match any known limiter.
 */
LIMITER parseLimiter(const std::string &s) {
    if (s == "NONE") return LIMITER::NONE;
    if (s == "MINMOD") return LIMITER::MINMOD;
    if (s == "SUPERBEE") return LIMITER::SUPERBEE;
    if (s == "VAN_ALBADA") return LIMITER::VAN_ALBADA;
    if (s == "VAN_LEER") return LIMITER::VAN_LEER;
    throw std::runtime_error("Unknown LIMITER: " + s);
}


/**
 * @brief Parse a string to obtain the corresponding FLUX_SOLVER enum value.
 * 
 * @param s The string representation of the flux solver.
 * 
 * @return FLUX_SOLVER The corresponding FLUX_SOLVER enum value.
 * 
 * @throws std::runtime_error if the string does not match any known flux solver.
 */
FLUX_SOLVER parseFluxSolver(const std::string &s) {
    if (s == "LAX_FRIEDRICHS") return FLUX_SOLVER::LAX_FRIEDRICHS;
    if (s == "ROE") return FLUX_SOLVER::ROE;
    if (s == "HLL") return FLUX_SOLVER::HLL;
    if (s == "HLLC") return FLUX_SOLVER::HLLC;
    throw std::runtime_error("Unknown FLUX_SOLVER: " + s);
}


/**
 * @brief Parse a string to obtain the corresponding boolean value.
 * 
 * @param s The string representation of the boolean value.
 * 
 * @return true 
 * @return false 
 * 
 * @throws std::runtime_error if the string does not match any known boolean representation.
 */
bool parseBool(const std::string &s) {
    std::string lower_s = lowercase(s);
    if (lower_s == "true" || lower_s == "1" || lower_s == "yes") return true;
    if (lower_s == "false" || lower_s == "0" || lower_s == "no") return false;
    throw std::runtime_error("Invalid boolean value: " + s);
}