class Cell {
    public:
        double x;
        double y;
        double z;
        double dx;
        double dy;
        double dz;
        double[] U; // Conserved variables
        double[] uWest; // Primitive variables at west face
        double[] uEast; // Primitive variables at east face
        double[] uNorth; // Primitive variables at north face
        double[] uSouth; // Primitive variables at south face
        double[] uTop; // Primitive variables at top face
        double[] uBottom; // Primitive variables at bottom face
        double[] flux;
        Material material; // Material properties. Could be fluid or solid
        CellType type; // inflow, outflow, or reflective boundary, fixed or dynamic object, or fluid

        Cell();
};