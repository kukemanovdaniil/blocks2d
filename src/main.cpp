#include "src/engine/Engine.hpp"
#include "src/engine/log/Log.hpp"

int main()
{
    Log::print("Programm started");
    
    Engine engine;

    if (!engine.init()) {
        Log::print("Engine init failed");
        return -1;
    }

    engine.run();

    return 0;
}
