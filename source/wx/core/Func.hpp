#pragma once

#include "wx/core/Ref.hpp"
#include <utility>

namespace wx {
	template <typename>
	class Func;

	template <typename R, typename... Args>
	class Func<R (Args...)> {
	private:
		struct IFuncObject: RefObject {
			virtual R invoke(Args... args) = 0;
		};

		template <typename O>
		struct FuncObject: IFuncObject {
			O object;

			FuncObject(O const& o) : object(o) {}

			R invoke(Args... args) override {
				return object(std::forward<Args>(args)...);
			}
		};

	public:
		Func() = default;

		Func(decltype(nullptr) ptr) {}

		template <typename F>
		Func(F const& f) {
			_object = new FuncObject<F>(f);
		}

		R operator()(Args... args) const {
			return _object->invoke(std::forward<Args>(args)...);
		}

		explicit operator bool() const {
			return _object.ptr() != nullptr;
		}

		IFuncObject* ptr() const {
			return _object.ptr();
		}

	private:
		Ref<IFuncObject> _object;
	};
}

