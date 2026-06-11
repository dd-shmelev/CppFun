// Jag.h: interface for the Jag structure.
//
//////////////////////////////////////////////////////////////////////

#pragma once

#include <string>
#include <vector>
#include <memory>
#include <numeric>
#include <sstream>
#include <cassert>

namespace prtl {

	struct Jag
	{
		using index_t = int;
		using element_indices_t = std::vector<index_t>;

		Jag() noexcept : _size(0) {}

		explicit Jag(size_t lastDimSize) noexcept : _size(lastDimSize) {
			assert(_size > 0);
		}

		explicit Jag(std::vector<std::unique_ptr<Jag>>& v_) noexcept : _size(0) {
			assert(!v_.empty());
			v.swap(v_);
		}

		Jag(const Jag& j) = delete;

		explicit Jag(Jag&& j) noexcept {
			_size = j._size;
			v.swap(j.v);
		}

		template <typename... Ts>
		explicit Jag(Ts&&... ts) noexcept : _size(0)
		{
			// Used in generated code in _Arrays.inc
			// 2d example:
			// 	m_Jag = Jag(5,3,1,1,1);
			// 3d:
			//  m_Jag = Jag(Jag(10,8),Jag(5,4),Jag(1,1));
			// See also generate() method
			_construct(std::forward<Ts>(ts)...);
		}

		Jag& operator= (const Jag&) = delete;

		Jag& operator= (Jag&& j) noexcept {
			assert(j._check(this));
			_size = j._size;
			v.swap(j.v);
			return *this;
		}

		template<typename T>
		Jag& operator<< (T sz) {
#ifdef _MSC_VER
			if constexpr (!std::is_integral_v<T>) {
				static_assert(false, "Jag dimension should be integral");
			}
#endif
			assert(sz > 0);
			v.emplace_back(new Jag(static_cast<size_t>(sz)));
			return *this;
		}

		Jag& operator<< (Jag* p) {
			assert(p != this && p->_check(this));
			v.emplace_back(p);
			return *this;
		}

		Jag& operator<< (Jag&& j) {
			v.emplace_back(new Jag(std::move(j)));
			return *this;
		}

		virtual ~Jag() noexcept {
			clear();
		}

		void clear() noexcept {
			v.clear();
		}

		size_t arity() const noexcept {
			if (_size > 0) {
				assert(v.empty());
				return 1;
			}

			if (!v.empty()) {
#ifdef _DEBUG
				assert(_check()); // arity is not the same on all paths
#endif
				return v[0]->arity() + 1;
			}
			assert(false);
			return 0;
		}

		// Size of the 1st dimension. Returns 0 on error
		size_t getDimSize() const noexcept {
			if (_size > 0)
				return _size;
			assert(v.size() > 0);
			return v.size();
		}

		// Size of the 2st dimension. Returns 0 on error
		size_t getDimSize(const index_t index) const noexcept {
			const auto i = index - 1;
			if (i < 0 || i >= static_cast<index_t>(v.size())) {
				assert(false); // indices specified by a caller point to an element or array slice that does not exist
				return 0;
			}
			return v[i]->getDimSize();
		}

		// Size of the Nth dimension. Returns 0 on error
		size_t getDimSize(const element_indices_t& indices) const noexcept {
			const size_t dim = indices.size(); // 0-based
			if (dim == 0) {
				return getDimSize();
			}
			else if (dim >= arity()) {
				assert(false); // too many indices specified by a caller
				return 0;
			}
			else {
				const auto i = indices[0] - 1;
				if (i < 0 || i >= static_cast<index_t>(v.size())) {
					assert(false); // indices specified by a caller point to an element or array slice that does not exist
					return 0;
				}
				return v[i]->_getDimSize(indices, dim, 1);
			}
		}

		// Indices of the first element
		void first(element_indices_t& indices) const {
			indices.resize(arity(), 1);
		}

		// Indices of the next existing element
		bool next(element_indices_t& indices) const {
			//assert(_check(indices));
			return _next(indices, 0);
		}

		// Total number of elements in the jagged array
		size_t totalNumberOfElements() const {
			if (_size > 0)
				return _size;
			auto total = [](size_t sz, const std::unique_ptr<prtl::Jag>& e) {
				return sz + e->totalNumberOfElements();
			};
			return std::accumulate(v.begin(), v.end(), (size_t)0, total);
		}

		// Ordinal position of the element in the jagged array
		// Returns 0 on error
		index_t pos(const element_indices_t& indices) const {
			assert(_check(indices));
			return _pos(indices, 0);
		}

		// Print
		void print() const {
			element_indices_t curElem;
			auto prn = [&]() {
				for (auto i : curElem)
					std::cout << i << " ";
				const auto p = pos(curElem);
				std::cout << "[" << p << "]\n";
			};
			first(curElem);
			prn();
			while (next(curElem))
				prn();
		}

		// Generate a call to Jag c'tor
		std::string generate() const {
			std::stringstream buf;
			if (_size > 0) {
				buf << _size;
				return buf.str();
			}
			buf << "prtl::Jag(";
			bool isFirst = true;
			for (const auto& p : v) {
				if (isFirst)
					isFirst = false;
				else
					buf << ",";
				buf << p->generate();
			}
			buf << ")";
			return buf.str();
		}

	private:
		template<typename T, typename... Ts>
		void _construct(T&& j, Ts&&... js) {
			_construct(std::forward<T>(j));
			_construct(std::forward<Ts>(js)...);
		}

		template<typename T>
		void _construct(T&& j) {
#ifdef _MSC_VER
			if constexpr (std::is_rvalue_reference_v<decltype(j)>) {
				*this << std::forward<T>(j);
			}
			else {
				static_assert(false, "Jag(Ts&&...) arguments should be rvalues");
			}
#elif defined __GNUC__
			* this << std::forward<T>(j);
#endif
		}

		size_t _getDimSize(const element_indices_t& indices, const size_t dim, const size_t _dim) const noexcept {
			if (_dim == dim) {
				return getDimSize();
			}
			else {
				const auto i = indices[_dim] - 1;
				if (i < 0 || i >= static_cast<index_t>(v.size())) {
					assert(false); // indices specified by a caller point to an element or array slice that does not exist
					return 0;
				}
				return v[i]->_getDimSize(indices, dim, _dim + 1);
			}
		}

		bool _next(element_indices_t& indices, size_t dim /* 0-based */) const {
			if (_size > 0) {
				// allow 0 here as we may use next to find the next existing element by specifing cur-1 index 
				if (indices[dim] < 0) {
					return false;
				}
				else if (indices[dim] < static_cast<index_t>(_size)) {
					++(indices[dim]);
					return true;
				}
				else {
					indices[dim] = 1;
					return false;
				}
			}
			else {
				auto index = indices[dim] - 1;
				if (index >= static_cast<index_t>(v.size())) {
					assert(false); // out of bounds
					return false;
				}
				auto flag = v[index]->_next(indices, dim + 1);
				if (flag) {
					return true;
				}
				else {
					if (indices[dim] < static_cast<index_t>(v.size())) {
						++(indices[dim]);
						return true;
					}
					else {
						indices[dim] = 1;
						return false;
					}
				}
			}
		}

		index_t _pos(const element_indices_t& indices, size_t dim /* 0-based */) const
		{
			if (_size > 0) {
				if (dim + 1 < indices.size()) {
					assert(false); // too many indices specified by a caller
					return 0;
				}
				else if (static_cast<index_t>(_size) >= indices[dim]) {
					return indices[dim];
				}
				else {
					assert(false); // out of bounds
					return 0;
				}
			}

			if (dim + 1 == indices.size()) {
				assert(false); // too few indices specified by a caller
				return 0;
			}

			if (!v.empty()) {
				index_t n = 0;
				const index_t k = static_cast<index_t>(indices[dim] - 1);
				assert(k >= 0 && k < static_cast<index_t>(v.size()));

				auto total = [](size_t sz, const std::unique_ptr<prtl::Jag>& e) {
					return sz + e->totalNumberOfElements();
				};

				n = static_cast<index_t>(std::accumulate(v.begin(), v.begin() + k, (size_t)0, total));

				n += v[k]->_pos(indices, dim + 1);
				return n;
			}
			else {
				assert(false); // error
				return 0;
			}
		}

#ifdef _DEBUG
		// Check arity on all paths
		bool _check() const noexcept {
			size_t _arity = 0;
			for (const auto& e : v)
			{
				const auto a = e->arity();
				assert(a > 0);
				if (_arity > 0 && a != _arity) {
					assert(false);
					return false;
				}
				_arity = a;
			}
			return true;
		}

		bool _check(const Jag* _this) const noexcept {
			for (const auto& p : v) {
				if (p.get() == _this || !p->_check(_this))
					return false;
			}
			return true;
		}

		bool _check(const element_indices_t& indices) const noexcept {
			for (auto i : indices) {
				if (i < 1) {
					assert(false); // out of bounds
					return false;
				}
			}
			return true;
		}

#endif

		std::vector<std::unique_ptr<Jag>> v;

		size_t _size; // size of the last dimension
	};

}
