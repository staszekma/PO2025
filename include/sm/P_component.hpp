/**
 * @file P_component.hpp
 * @author Stanislaw Mazurski (smazurski@student.agh.edu.pl)
 * @brief Proportional component of PID regulator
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
     * @brief Proportional component of PID regulator
     * 
     * @tparam T Typ can be all numeric type (ex int, float...)
     */
    template <typename T>
    class Pro : public Component<T>{
        public:
        /**
         * @brief inheriting constructors
         * 
         */
        using Component<T>::Component;

        /**
         * @brief Calculate Proportional response
         * 
         * @param error value of error
         * @param dt time from last calculate() function (default dt = 1, doesn't matter in this component)
         * @return T Calculated Proportional response
         */

        T calculate(const T& error, const T& dt = 1) override{
            T value = this->m_K*error;
            return value;
        }
    };
}