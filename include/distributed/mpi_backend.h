#pragma once

namespace astro
{

    class MPIBackend
    {
    public:
        static void init(int *argc, char ***argv);
        static void finalize();
        static int rank();
        static int size();
    };

}