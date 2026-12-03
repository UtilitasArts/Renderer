#pragma once
#include <chrono>

namespace Timer {
static constexpr uint64_t NanoSecond    = 1'000'000'000;
    class Timer{
        public:
            uint64_t  GetElapsedNanoSeconds(bool reset = false);
            double    GetElapsedSeconds(bool bPrint = false);
            void      Start();
            
        private:
            std::chrono::high_resolution_clock::time_point start_time;
    };

    class TimeStepManager{
        public: 
            TimeStepManager(uint64_t FramePerSeconds) :
            FPS{FramePerSeconds}  {}
            
            void   MeasureTimeStep();
            bool   IncTimeStep();
            bool   CapTimeStep(); 

            double GetFixedTimeSeconds();
            double GetFrameTimeSeconds();
            void   Start();
            void   log();

            Timer FrameTimer;
            Timer WorldTimer;
            uint64_t FixedTime   = 0;
            uint64_t Accumulator = 0;
            uint64_t FrameCount  = 0;
            uint64_t FrameTime   = 0;
            double   Alpha       = 0; 
        
            uint64_t FPS           = 60;            
            uint64_t TimeStep      = NanoSecond/FPS;  
            uint64_t MaxFrameTime  = TimeStep * 25;
            double   fixed_dt      = 1.0/(double)FPS;
    };


}
