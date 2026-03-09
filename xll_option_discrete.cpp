// xll_option_discrete.cpp
#include <vector>
#include <stdexcept>
#include "fms_option_discrete.h"
#include "xll_ml.h"

#undef CATEGORY
#define CATEGORY L"OPTION"

using namespace xll;
using namespace fms::option;

// Convert Excel numeric cell/range to std::vector<double>
static std::vector<double> to_vector(const LPOPER px)
{
	std::vector<double> v;

	if (!px) {
		throw std::runtime_error("null Excel pointer");
	}

	// Range
	if (px->xltype & xltypeMulti) {
		const auto rows = px->val.array.rows;
		const auto cols = px->val.array.columns;
		const auto n = rows * cols;
		const auto pa = px->val.array.lparray;

		v.reserve(n);
		for (int i = 0; i < n; ++i) {
			if (pa[i].xltype & xltypeNum) {
				v.push_back(pa[i].val.num);
			}
			else if (pa[i].xltype & xltypeInt) {
				v.push_back(pa[i].val.w);
			}
			else {
				throw std::runtime_error("range contains non-numeric value");
			}
		}
	}
	// Single numeric cell
	else if (px->xltype & xltypeNum) {
		v.push_back(px->val.num);
	}
	else if (px->xltype & xltypeInt) {
		v.push_back(px->val.w);
	}
	else {
		throw std::runtime_error("argument must be a numeric cell or range");
	}

	return v;
}

AddIn xai_option_discrete(
	Function(XLL_HANDLEX, L"xll_option_discrete", L"\\" CATEGORY L".DISCRETE")
	.Arguments({
		Arg(XLL_LPOPER, L"x", L"is the range of x values."),
		Arg(XLL_LPOPER, L"p", L"is the range of probabilities."),
		})
		.Uncalced()
	.Category(CATEGORY)
	.FunctionHelp(L"Return handle to discrete option pricing model.")
);

HANDLEX WINAPI xll_option_discrete(const LPOPER px, const LPOPER pp)
{
#pragma XLLEXPORT
	HANDLEX result = INVALID_HANDLEX;

	try {
		std::vector<double> xv = to_vector(px);
		std::vector<double> pv = to_vector(pp);

		if (xv.size() != pv.size()) {
			throw std::runtime_error("x and p must have the same size");
		}
		if (xv.empty()) {
			throw std::runtime_error("x and p must be non-empty");
		}

		handle<base<>> m_(new discrete::model<>(xv.size(), xv.data(), pv.data()));
		ensure(m_);
		result = m_.get();
	}
	catch (const std::exception& ex) {
		XLL_ERROR(ex.what());
	}
	catch (...) {
		XLL_ERROR(__FUNCTION__ ": unknown exception");
	}

	return result;
}