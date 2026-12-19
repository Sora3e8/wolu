#ifndef TESTKIT_HANDLERS
#define TESTKIT_HANDLERS

int help(int argc, char* argv[]);
int magic(int argc, char* argv[]);

struct Handler
{
    const char* arg;
    int (*func)(int argc, char* argv[]);
    const char* descr;
};

const Handler handlers[] = {
  { "--magic", &magic, "Calls magic packet sender on lo and tests if the packet is received" },
  { "--help", &help, "Prints this table." }
};
int handler(int argc, char* argv[]);

#endif // !TESTKIT_HANDLERS
