#ifndef WOL_HPP
#define WOL_HPP

int help(int argc, char* argv[]);
int send_wol(int argc, char* argv[]);
int set_debug(int argc, char* argv[]);

struct Handler
{
    const char* argl;
    const char* arg;
    int (*func)(int argc, char* argv[]);
    const char* descr;
};

const Handler handlers[] = {
  { "--help", "-h", &help, "Prints this table." },
  { "--debug", "--debug", &set_debug, "Debug mode for testing." },
};
int handler(int argc, char* argv[]);

#endif // !WOL_HANDLERS
