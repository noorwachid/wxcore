#pragma once

#include "WxCore/Ref.h"
#include <utility>

namespace Wx {
	template <typename>
	class Func;

	template <typename R, typename... Args>
	class Func<R (Args...)> {
	private:
		struct IFuncObject: RefObject {
			virtual R Invoke(Args&&... args) = 0;
		};

		template <typename O>
		struct FuncObject: IFuncObject {
			O object;

			FuncObject(O const& o) : object(o) {}

			R Invoke(Args&&... args) override {
				return object(std::forward<Args>(args)...);
			}
		};

	public:
		Func() = default;

		template <typename F>
		Func(F const& f) {
			_object = new FuncObject<F>(f);
		}

		R operator()(Args&&... args) const {
			return _object->Invoke(std::forward<Args>(args)...);
		}

		explicit operator bool() const {
			return _object;
		}

		IFuncObject* const& Ptr() const {
			return _object.Ptr();
		}

	private:
		Ref<IFuncObject> _object;
	};
}
