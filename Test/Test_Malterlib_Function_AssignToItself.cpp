// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

using namespace NMib;
using namespace NMib::NFunction;

namespace
{
	struct CFunctionAssignToItself_Tests : public NTest::CTest
	{
		void f_DoTests();
	};

	template <typename tf_FFunction>
	void fg_TestAssignToItself()
	{
		int Value = 5;
		tf_FFunction fFunction = [Value]
			{
				return Value;
			}
		;

		{
			DMibTestPath("NonConst");
			auto &fAlias = fFunction;
			fFunction = fAlias;
			DMibAssertTrue(!!fFunction);
			DMibExpect(fFunction(), ==, 5);
		}

		{
			DMibTestPath("Const");
			auto const &fAlias = fFunction;
			fFunction = fAlias;
			DMibAssertTrue(!!fFunction);
			DMibExpect(fFunction(), ==, 5);
		}
	}

	void CFunctionAssignToItself_Tests::f_DoTests()
	{
		DMibTestSuite("Function")
		{
			fg_TestAssignToItself<TCFunction<int ()>>();
		};

		DMibTestSuite("NoAlloc")
		{
			fg_TestAssignToItself<TCFunctionNoAlloc<int ()>>();
		};

		DMibTestSuite("NoAllocNotSeparateCall")
		{
			fg_TestAssignToItself<TCFunction<int (), TCFunctionNoAllocOptions<true, sizeof(void *), TCFunctionNoAllocOptions<>::mc_Alignment, false>>>();
		};
	}

	DMibTestRegister(CFunctionAssignToItself_Tests, Malterlib::Function);
}
