#ifndef BITUM_API_MATRIX_H
#define BITUM_API_MATRIX_H

#include <stdint.h>
#include <stddef.h>
#include <string.h>

#include "bitum/Constants.h"
#include "bitum/Vector.h"

namespace bitum {
	namespace detail {
		template <typename num_t, size_t t_size>
		class CMatrixColumn {
			num_t (&m_col)[t_size];
			
			public:
				constexpr CMatrixColumn(num_t (&col)[t_size]) : m_col(col) {};
				
				constexpr num_t& operator[](size_t index) {
					return m_col[index];
				}
				
				constexpr const num_t& operator[](size_t index) const {
					return m_col[index];
				}
				
				constexpr operator CVector<num_t, t_size>() const {
					return CVector<num_t, t_size>(m_col);
				}
		};
	}
	
	template <typename num_t, size_t t_size>
	class CMatrix {
		static_assert(t_size >= 2, "Matrix must be at least 2x2");
		
		using this_t 			= CMatrix<num_t, t_size>;
		using column_t 			= detail::CMatrixColumn<num_t, t_size>;
		using const_column_t 	= detail::CMatrixColumn<const num_t, t_size>;
		
		num_t m_aData[t_size][t_size] {0};
		
		template <typename lambda_t>
		constexpr void ForEach(lambda_t callback) {
			for(size_t i = 0; i < t_size*t_size; i++) {
				callback(i, m_aData[i / t_size][i % t_size]);
			}
		}
		
		template <typename lambda_t>
		constexpr void ForEach(lambda_t callback) const {
			for(size_t i = 0; i < t_size*t_size; i++) {
				callback(i, m_aData[i / t_size][i % t_size]);
			}
		}
		
		public:
			constexpr CMatrix() = default;
			constexpr CMatrix(const this_t& other) = default;
			
			template <typename other_num_t, typename... args_t>
			constexpr CMatrix(other_num_t first, args_t... args) {
				static_assert(sizeof...(args_t)+1 == t_size*t_size, "Invalid number of matrix arguments");
				
				size_t idx = 1;
				
				m_aData[0][0] = (num_t)first;
				([&]{
					m_aData[idx / t_size][idx % t_size] = (num_t)args;
					idx++;
				}(), ...);
			}
			
			template <typename other_num_t>
			constexpr CMatrix(CMatrix<other_num_t, t_size> other) {
				num_t* data = &m_aData[0][0];
				
				for(size_t i = 0; i < t_size*t_size; i++) {
					data[i] = (num_t)other.Data()[i];
				}
			}
			
			constexpr column_t operator[](size_t index) {
				return column_t(m_aData[index]);
			} 
			
			constexpr const_column_t operator[](size_t index) const {
				return const_column_t(m_aData[index]);
			}
			
			constexpr size_t Side() const {
				return t_size;
			}
			
			constexpr num_t* Data() {
				return &m_aData[0][0];
			}
			
			constexpr const num_t* Data() const {
				return &m_aData[0][0];
			}
			
			template <typename other_num_t>
			explicit operator CMatrix<other_num_t, t_size>() const {
				return CMatrix<other_num_t, t_size>(*this);
			}

			constexpr this_t operator+(const this_t& other) const {
				this_t out;
				this->ForEach([&](size_t i, const num_t& current){
					out.Data()[i] = current + other.Data()[i];
				});
				return out;
			}
			
			constexpr this_t operator-(const this_t& other) const {
				this_t out;
				this->ForEach([&](size_t i, const num_t& current){
					out.Data()[i] = current - other.Data()[i];
				});
				return out;
			}

			constexpr this_t& operator+=(const this_t& other) {
				this->ForEach([&](size_t i, num_t& current){
					current += other.Data()[i];
				});
				return *this;
			}
			
			constexpr this_t& operator-=(const this_t& other) {
				this->ForEach([&](size_t i, num_t& current){
					current -= other.Data()[i];
				});
				return *this;
			}
			
			template <typename other_num_t>
			constexpr this_t operator*(other_num_t x) const {
				this_t out;
				this->ForEach([&](size_t i, const num_t& current){
					out.Data()[i] = current * (num_t)x;
				});
				return out;
			}
			
			template <typename other_num_t>
			constexpr this_t operator/(other_num_t x) const {
				this_t out;
				this->ForEach([&](size_t i, const num_t& current){
					out.Data()[i] = current / ((num_t)x + EPSILON);
				});
				return out;
			}
			
			
	};
	
	using Mat2f = CMatrix<float_t, 2>;
	using Mat3f = CMatrix<float_t, 3>;
	using Mat4f = CMatrix<float_t, 4>;
}

#endif
