
#include "Door.hpp"
#include "Pins.hpp"

Door::Door() : motors_controller_(PIN_IN1_MOTORS, PIN_IN2_MOTORS, PIN_IN3_MOTORS, PIN_IN4_MOTORS), open_(false) {}

bool Door::open() 
{
    if (open_) return true; // Already open

    motors_controller_.forward();

    // Read torque 
    int n_samples = 0; 
    uint32_t samples[10] = {0};

    uint32_t mean = 0;

    while (mean < MOTOR_STALL_THRESHOLD)
    {
        // Get sample
        if (n_samples < 10)
        {
            // Insert
            samples[n_samples] = analogRead(MOTOR_SHUNT_PIN);
            n_samples++;
        }
        else if (n_samples == 10)
        {
            // Move
            for (int i = 0; i < 9; i++)
            {
                samples[i] = samples[i+1];
            }
            // Insert 
            samples[9] = analogRead(MOTOR_SHUNT_PIN);
        }


        // Compute mean
        for (int i = 0; i < n_samples; i++)
        {
            mean += samples[i];
        }

        mean /= n_samples;

        delay(100);
    }

    motors_controller_.stop();
    open_ = true;
    return true;
}


bool Door::close()
{
    if (!open_) return true; // Already closed
    
    motors_controller_.backward();

    delay(CLOSING_TIME_MILLISECONDS);
   
    motors_controller_.stop();
    open_ = false;
    return true;
}

bool Door::isOpen() const 
{
    return open_;
}

bool Door::isClose() const
{
    return !open_;
}