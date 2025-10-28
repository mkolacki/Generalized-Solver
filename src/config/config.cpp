#include "generalized_solver/config/config.hpp"
#include "generalized_solver/utility/string_utils.hpp"
#include <sstream>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <map>


/**
 * @brief Convert the current configuration parameters to a human-readable
 * string format.
 * 
 * Each parameter is listed on its own line, prefixed by its name and a colon,
 * followed by its value.
 * 
 * @return std::string A string representation of the current configuration.
 */
std::string Configuration::toString() const {
	std::ostringstream out;
	out << std::boolalpha;

	// enumToString helpers take non-const references, so make local copies
	SOLVER_TYPE st = solver_type;
	METHOD m = method;
	GEOMETRY g = geometry;
	BOUNDARY_CONDITIONS bc = boundary_conditions;
	UNITS u = units;
	RECONSTRUCTION_SCHEME rs = reconstruction_scheme;
	ORDER ro = reconstruction_order;
	LIMITER lim = limiter;
	FLUX_SOLVER fs = flux_solver;

	// Header / problem definition
	out << "solver_type:             " << enumToString(st) << '\n';
	out << "testing:                 " << testing << '\n';
	out << "method:                  " << enumToString(m) << '\n';
	out << "geometry:                " << enumToString(g) << '\n';
	out << "boundary_conditions:     " << enumToString(bc) << '\n';
	out << "units:                   " << enumToString(u) << '\n';
	out << "reconstruction_scheme:   " << enumToString(rs) << '\n';
	out << "reconstruction_order:    " << enumToString(ro) << '\n';
	out << "limiter:                 " << enumToString(lim) << '\n';
	out << "flux_solver:             " << enumToString(fs) << '\n' << '\n';

	// Domain
	out << "x1_min:                  " << x1_min << '\n';
	out << "x1_max:                  " << x1_max << '\n';
	out << "n_x1:                    " << n_x1 << '\n' << '\n';

	out << "x2_min:                  " << x2_min << '\n';
	out << "x2_max:                  " << x2_max << '\n';
	out << "n_x2:                    " << n_x2 << '\n' << '\n';

	out << "x3_min:                  " << x3_min << '\n';
	out << "x3_max:                  " << x3_max << '\n';
	out << "n_x3:                    " << n_x3 << '\n' << '\n';

	out << "n_ghost_x1:              " << n_ghost_x1 << '\n';
	out << "n_ghost_x2:              " << n_ghost_x2 << '\n';
	out << "n_ghost_x3:              " << n_ghost_x3 << '\n' << '\n';

	out << "max_iter:                " << max_iter << '\n';
	out << "max_duration:            " << max_duration << '\n';
	out << "n_rk_steps:              " << n_rk_steps << '\n';
	out << "cfl:                     " << cfl << '\n';

	return out.str();
}


/**
 * @brief Write the current configuration parameters to a text file.
 * 
 * The configuration is written in a human-readable format, with each
 * parameter on its own line, prefixed by its name and a colon, followed by its
 * value.
 * 
 * @param file_name The path to the output configuration file.
 * 
 * @throws std::runtime_error if there are any issues opening the file for
 * writing.
 */
void Configuration::writeConfigToFile(const std::string &file_name) const {
	std::ofstream ofs(file_name);
	if (!ofs) {
		throw std::runtime_error("Unable to open file for writing: " + file_name);
	}
	ofs << this->toString();
}


/**
 * @brief Parse a configuration file into a map of key-value pairs.
 * 
 * The configuration file should have each parameter on its own line, prefixed
 * by its name and a colon, followed by its value. Lines starting with '#' or
 * empty lines are ignored. Comments can be added using '//' and will be
 * ignored.
 * 
 * @param file_name The path to the configuration file.
 * 
 * @return std::map<std::string, std::string> A map containing the parsed
 * key-value pairs from the configuration file.
 * 
 * @throws std::runtime_error if there are any issues reading the file.
 */
std::map<std::string, std::string> parseConfigFile(const std::string &file_name) {
	std::ifstream ifs(file_name);
	if (!ifs) {
		throw std::runtime_error("Unable to open configuration file: " + file_name);
	}

	std::map<std::string, std::string> m;
	std::string line;

	while (std::getline(ifs, line)) {
		// skip empty lines and comment lines
		std::string s = trim(line);
		size_t delimeter_pos = s.find(':');
		size_t comment_pos = s.find("//");

		if (s.empty() || s[0] == '#' || delimeter_pos == std::string::npos || comment_pos < delimeter_pos) {
			continue;
		}
		if (comment_pos == std::string::npos) {
			comment_pos = s.size();
		}

		std::string key = trim(s.substr(0, delimeter_pos));
		std::string value = trim(s.substr(delimeter_pos + 1, comment_pos - delimeter_pos - 1 ));
		m[key] = value;
	}

	return m;
}


/**
 * @brief Load configuration parameters from a text file.
 * 
 * The configuration file should follow the format produced by the
 * Configuration::toString() method. Each parameter should be on its own line,
 * prefixed by its name and a colon, followed by its value.
 * 
 * @param file_name The path to the configuration file.
 * 
 * @return Configuration An instance of the Configuration class populated with
 * the parameters read from the file.
 * 
 */
Configuration loadConfigFromFile(const std::string &file_name) {
	std::map<std::string, std::string> m = parseConfigFile(file_name);

	// helper to get value or throw
	auto get = [&](const std::string &key)->std::string{
		if (m.find(key) != m.end()) return m[key];
		throw std::runtime_error("Missing parameter in config: " + key);
		return nullptr;
	};

	// Parse enums and values
	SOLVER_TYPE solver = parseSolverType(get("solver_type"));
	bool testing_val = parseBool(get("testing"));
	METHOD method_val = parseMethod(get("method"));
	GEOMETRY geometry_val = parseGeometry(get("geometry"));
	BOUNDARY_CONDITIONS bc_val = parseBoundaryCondition(get("boundary_conditions"));
	UNITS units_val = parseUnitsType(get("units"));
	RECONSTRUCTION_SCHEME recon_val = parseReconstructionScheme(get("reconstruction_scheme"));
	ORDER order_val = parseOrder(get("reconstruction_order"));
	LIMITER limiter_val = parseLimiter(get("limiter"));
	FLUX_SOLVER flux_val = parseFluxSolver(get("flux_solver"));

	double x1_min_v = std::stod(get("x1_min"));
	double x1_max_v = std::stod(get("x1_max"));
	int n_x1_v = std::stoi(get("n_x1"));

	double x2_min_v = std::stod(get("x2_min"));
	double x2_max_v = std::stod(get("x2_max"));
	int n_x2_v = std::stoi(get("n_x2"));

	double x3_min_v = std::stod(get("x3_min"));
	double x3_max_v = std::stod(get("x3_max"));
	int n_x3_v = std::stoi(get("n_x3"));

	int n_ghost_x1_v = std::stoi(get("n_ghost_x1"));
	int n_ghost_x2_v = std::stoi(get("n_ghost_x2"));
	int n_ghost_x3_v = std::stoi(get("n_ghost_x3"));

	int max_iter_v = std::stoi(get("max_iter"));
	double max_duration_v = std::stod(get("max_duration"));
	int n_rk_steps_v = std::stoi(get("n_rk_steps"));
	double cfl_v = std::stod(get("cfl"));

	return Configuration(
		solver, testing_val, method_val,
		geometry_val, bc_val, units_val,
		recon_val, order_val, limiter_val, flux_val,
		x1_min_v, x1_max_v, n_x1_v,
		x2_min_v, x2_max_v, n_x2_v,
		x3_min_v, x3_max_v, n_x3_v,
		n_ghost_x1_v, n_ghost_x2_v, n_ghost_x3_v,
		max_iter_v, max_duration_v, n_rk_steps_v, cfl_v
	);

}