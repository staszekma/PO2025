/**
 * @file I_component.hpp
 * @author Stanislaw Mazurski (smazurski@student.agh.edu.pl)
 * @brief integral component of PID regulator
 * @version 1.0
 * @date 2026-01-13
 * 
 * @copyright Copyright (c) 2026 Stanislaw (421527). Project carried out as part of the Object-Oriented Programming course.
 * 
 */

#pragma once

#include "Component.hpp"

namespace sm{
    /**
     * @brief Integral component of PID regulator
     * 
     * @tparam T Typ can be all numeric type (ex int, float...)
     */
    template <typename T>
    class Int : public Component<T>{
        private:
        T m_integral = 0; ///<value of integral
        bool m_activedelete = 0; ///<flag of activedlete
        
        public:
        /**
         * @brief inheriting constructors
         * 
         */
        using Component<T>::Component;

        /**
         * @brief calculate Integral response
         * *if active delete component slowly decrese integral value
         * 
         * @param error value of error
         * @param dt time from last calculate() function (default dt = 1)
         * @return T calculated Integral response
         */

        T calculate(const T& error, const T& dt = 1) override{
            T value = 0;
            if (!m_activedelete){
                m_integral += error*dt;
                value = this->m_K*m_integral;
            }else{
                m_integral *= 0.95;
                value = this->m_K*m_integral;
            }
            return value;
        }

        /**
         * @brief 
         * 
         * @param start flag of delete
         * @return true if activedelete sucesfully active
         */

        bool activeDelete(bool start = 1) override{
            m_activedelete = start;
            return 1;
        }

        /**
         * @brief getter of last calculate value
         * 
         * @return T vallue of actual integral
         */

        T getval() override{
            return this->m_K*m_integral;
        }
    };
}