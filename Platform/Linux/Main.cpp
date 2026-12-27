// The entry point of the servers, which are WinMain programs.

#include <windows.h>

#include <string>
#include <sys/resource.h>

int main(int argc, char** argv)
{
    // A connection is a descriptor; the usual limit of 1024 is lower than the players of a shard.
    rlimit limit;
    if (getrlimit(RLIMIT_NOFILE, &limit) == 0)
    {
        limit.rlim_cur = limit.rlim_max;
        setrlimit(RLIMIT_NOFILE, &limit);
    }
    std::string strLine;
    for (int i = 1; i < argc; ++i)
        strLine.append(i > 1 ? " " : "").append(argv[i]);
    int n = WinMain(NULL, NULL, &strLine[0], 1);
    fflush(NULL);
    return n == 0 ? 0 : 1;
}
