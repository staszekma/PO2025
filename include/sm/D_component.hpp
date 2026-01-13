/**
 * @file D_component.hpp
 * @author Stanislaw Mazurski (smazurski@student.agh.edu.pl)
 * @brief Diferencial component of PID regulator
 * @version 1.0
 * @date 2026-01-13
 * 
 * @copyright Copyright (c) 2026 Stanislaw (421527). Project carried out as part of the Object-Oriented Programming course.
 * 
 */

#pragma once

#ifdef USE_EXCEPTIONS
    #include <stdexcept>
#endif

#include "Component.hpp"

namespace sm{
    /**
     * @brief Differencial component of PID regulator
     * 
     * @tparam T Typ can be all numeric type (ex int, float...)
     */
    template <typename T>
    class Div : public Component<T>{
        private:
        T m_previous_error = 0; ///value of previous error
        public:
        /**
         * @brief inheriting constructors
         * 
         */
        using Component<T>::Component;

        /**
         * @brief Calculate Differenicial
         * 
         * @param error value of error
         * @param dt time from last calculate() function (default dt = 1)
         * @return T calculated Differential response
         */

        T calculate(const T& error, const T& dt = 1) override{
            T value = 0;
            if (dt<=0){
                #ifdef USE_EXCEPTIONS
                    throw std::invalid_argument("dt <= 0");
                #else
                    return 0;
                #endif
            }
            value = this->m_K*(error-m_previous_error)/dt;
            m_previous_error = error;
            return value;
        }
    };
}