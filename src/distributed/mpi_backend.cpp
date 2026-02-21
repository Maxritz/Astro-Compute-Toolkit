#include "../../include/distributed/mpi_backend.h"
#ifdef HAS_MPI
#include <mpi.h>
#endif

namespace astro
{

    void MPIBackend::init(int *argc, char ***argv)
    {
#ifdef HAS_MPI
        MPI_Init(argc, argv);
#endif
    }

    void MPIBackend::finalize()
    {
#ifdef HAS_MPI
        MPI_Finalize();
#endif
    }

    int MPIBackend::rank()
    {
#ifdef HAS_MPI
        int r;
        MPI_Comm_rank(MPI_COMM_WORLD, &r);
        return r;
#else
        return 0;
#endif
    }

    int MPIBackend::size()
    {
#ifdef HAS_MPI
        int s;
        MPI_Comm_size(MPI_COMM_WORLD, &s);
        return s;
#else
        return 1;
#endif
    }

}