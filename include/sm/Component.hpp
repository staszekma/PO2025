/**
 * @file Component.hpp
 * @author Stanislaw Mazurski (smazurski@student.agh.edu.pl)
 * @brief Parent class for all PID components
 * @version 1.0
 * @date 2026-01-13
 * 
 * @copyright Copyright (c) 2026 Stanislaw (421527). Project carried out as part of the Object-Oriented Programming course.
 * 
 */

#pragma once



namespace sm{
    /**
     * @brief Parent class for all PID regulator components.
     * *methods
     * *constructors
     * *destructor
     * *getters
     * *setters
     * *operator overloading
     * 
     * @tparam T Typ can be all numeric type (ex int, float...)
     */
    template <typename T>
    class Component{
        protected:
        T m_K = 0; ///< value of component amplification
        
        public:
        Component() : m_K(0){} ///< devault constructor
        /**
         * @brief Construct a new Component object
         * 
         * @param K value of amplification
         */
        Component(T K) : m_K(K){}

        /**
         * @brief calculate component response
         * 
         * @param error value of error
         * @param dt time from last calculate() function (default dt = 1)
         * @return T calculated component response
         */
        virtual T calculate(const T& error, const T& dt = 1) = 0;
        
        /**
         * @brief active delete metode used only in Integral component
         * 
         * @param start state of active delete
         * @return true if delete activated
         */
        virtual bool activeDelete(bool start = 1){return 0;}

        /**
         * @brief get last calculate response value 
         * 
         * @return T 
         */

        virtual T getval(){return 0;}

        /**
         * @brief set amplification value
         * 
         * @param K value of new component amplification
         * @return true if amplification changed sucessfully
         */

        bool setK(T K){
            m_K = K;
            return 1;
        }

        /**
         * @brief get amplification value
         * 
         * @return T amplification value
         */

        T getK(){
            return m_K;
        }

        /**
         * @brief overloaded "==" operator with two components
         * 
         * @param other commponent
         * @return true if both amplification are equale
         * @return false otherwise
         */

        bool operator==(const Component& other) const {
            return m_K == other.m_K;
        }

        /**
         * @brief overloaded "==" operator with component and number
         * 
         * @param value T number value
         * @return true if amplification and value are equale
         * @return false otherwise
         */

        bool operator==(const T& value) const {
            return m_K == value;
        }

        /**
         * @brief overloaded "==" operator with number and component (reverse order)
         * 
         * @param value T number value
         * @param comp component
         * @return true if value and amplification are equale
         * @return false otherwise
         */

        friend bool operator==(const T& value, const Component<T>& comp){
            return value == comp.m_K;
        }

        /**
         * @brief overloaded "!=" operator with two components
         * 
         * @param other commponent
         * @return true if both amplification don't are equale
         * @return false otherwise
         */

        bool operator!=(const Component& other) const {
            return m_K != other.m_K;
        }

        /**
         * @brief overloaded "!=" operator with component and number
         * 
         * @param value T number value
         * @return true if value and amplification don't are equale
         * @return false otherwise
         */

        bool operator!=(const T& value) const {
            return m_K != value;
        }

        /**
         * @brief overloaded "!=" operator with number and component (reverse order)
         * 
         * @param value T number value
         * @param comp component
         * @return true if value and amplification don't are equale
         * @return false otherwise
         */

        friend bool operator!=(const T& value, const Component<T>& comp){
            return value != comp.m_K;
        }

        /**
         * @brief overloaded ">" operator with two components
         * 
         * @param other commponent
         * @return true if firs component amplification greater
         * @return false otherwise
         */

        bool operator>(const Component& other) const {
            return m_K > other.m_K;
        }

        /**
         * @brief overloaded ">" operator with component and number
         * 
         * @param value T number value
         * @return true if component amplification greater
         * @return false otherwise
         */

        bool operator>(const T& value) const {
            return m_K > value;
        }

        /**
         * @brief overloaded ">" operator with number and component (reverse order)
         * 
         * @param value T number value
         * @param comp component
         * @return true if value greater
         * @return false otherwise
         */

        friend bool operator>(const T& value, const Component<T>& comp){
            return value > comp.m_K;
        }

        /**
         * @brief overloaded "<" operator with two components
         * 
         * @param other commponent
         * @return true if second component amplification greater
         * @return false otherwise
         */

        bool operator<(const Component& other) const {
            return m_K < other.m_K;
        }

        /**
         * @brief overloaded "<" operator with component and number
         * 
         * @param value T number value
         * @return true if value greater
         * @return false otherwise
         */

        bool operator<(const T& value) const {
            return m_K < value;
        }

        /**
         * @brief overloaded "<" operator with number and component (reverse order)
         * 
         * @param value T number value
         * @param comp component
         * @return true if commponent aplification greater
         * @return false otherwise
         */

        friend bool operator<(const T& value, const Component<T>& comp){
            return value < comp.m_K;
        }

        /**
         * @brief overloaded ">=" operator with two components
         * 
         * @param other commponent
         * @return true if first amplification greater or are equale
         * @return false otherwise
         */

        bool operator>=(const Component& other) const {
            return m_K >= other.m_K;
        }

        /**
         * @brief overloaded ">=" operator with component and number
         * 
         * @param value T number value
         * @return true if component amplification greater or are equale
         * @return false otherwise
         */

        bool operator>=(const T& value) const {
            return m_K >= value;
        }

        /**
         * @brief overloaded ">=" operator with number and component (reverse order)
         * 
         * @param value T number value
         * @param comp component
         * @return true if value greater or are equale
         * @return false otherwise
         */

        friend bool operator>=(const T& value, const Component<T>& comp){
            return value >= comp.m_K;
        }

        /**
         * @brief overloaded "<=" operator with two components
         * 
         * @param other commponent
         * @return true if second amplification greater or are equale
         * @return false otherwise
         */

        bool operator<=(const Component& other) const {
            return m_K <= other.m_K;
        }

        /**
         * @brief overloaded "<=" operator with component and number
         * 
         * @param value T number value
         * @return true if value greater or are equale
         * @return false otherwise
         */

        bool operator<=(const T& value) const {
            return m_K <= value;
        }

        /**
         * @brief overloaded "<=" operator with number and component (reverse order)
         * 
         * @param value T number value
         * @param comp component
         * @return true if component amplification greater or are equale
         * @return false otherwise
         */

        friend bool operator<=(const T& value, const Component<T>& comp){
            return value <= comp.m_K;
        }

        /**
         * @brief overload "+=" operator with component and value (only this order)
         * 
         * @param value value of increse
         * @return Component& reference to the updated component object.
         */

        Component& operator+=(const T& value) {
            m_K += value;
            return *this;
        }

        /**
         * @brief overload "+=" operator with two component
         * 
         * @param other component
         * @return Component& reference to the updated component object.
         */

        Component& operator+=(const Component& other) {
            m_K += other.m_K;
            return *this;
        }

        /**
         * @brief overload "-=" operator with component and value (only this order)
         * 
         * @param value value of decrese
         * @return Component& reference to the updated component object.
         */
        
        Component& operator-=(const T& value) {
            m_K -= value;
            return *this;
        }

        /**
         * @brief overload "-=" operator with two component
         * 
         * @param other component
         * @return Component& reference to the updated component object.
         */

        Component& operator-=(const Component& other) {
            m_K -= other.m_K;
            return *this;
        }

        /**
         * @brief overload "*=" operator with two components
         * 
         * @param other component
         * @return Component& reference to the updated component object.
         */

        Component& operator*=(const Component& other) {
            m_K *= other.m_K;
            return *this;
        }
        
        /**
         * @brief overload "*=" operator with component and value (only this order)
         * 
         * @param value value of multiply
         * @return Component& reference to the updated component object.
         */

        Component& operator*=(const T& value) {
            m_K *= value;
            return *this;
        }

        /**
         * @brief overload "/=" operator with two components
         * 
         * @param other component
         * @return Component& reference to the updated component object.
         */

        Component& operator/=(const Component& other) {
            m_K /= other.m_K;
            return *this;
        }

        /**
         * @brief overload "/=" operator with component and value (only this order)
         * 
         * @param value value of division
         * @return Component& reference to the updated component object.
         */

        Component& operator/=(const T& value) {
            m_K /= value;
            return *this;
        }

        /**
         * @brief Destroy the Component object
         * 
         */

        virtual ~Component(){}

    };
}