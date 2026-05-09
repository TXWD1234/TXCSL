#include "Project.hpp"

// int main() {


// 	std::cin.ignore();
// 	std::cin.get();
// 	return 0;
// }


int main() {
	struct TestCase {
		std::string_view expression;
		float expected;
	};

	const TestCase tests[] = {
		// Basics
		{ "1 + 2", 3.f },
		{ "10 - 3", 7.f },
		{ "2 * 6", 12.f },
		{ "9 / 3", 3.f },

		// Operator precedence
		{ "1 + 2 * 3", 7.f },
		{ "10 - 2 * 3", 4.f },
		{ "2 * 3 + 4 * 5", 26.f },

		// Parentheses
		{ "(1 + 2) * 3", 9.f },
		{ "(10 - 2) * (3 + 4)", 56.f },

		// Your original
		{ "1*2+(3-4)*5-6+7*8-(9-(10+11*12))*13", 1776.f },

		// Deep nesting
		{ "((2 + 3))", 5.f },
		{ "((2 + 3) * (4 - 1))", 15.f },
		{ "(((2)))", 2.f },

		// Chained same-precedence
		{ "1 + 2 + 3 + 4", 10.f },
		{ "10 - 3 - 2 - 1", 4.f },
		{ "2 * 3 * 4", 24.f },

		// Mixed depth
		{ "1 + (2 + (3 + (4)))", 10.f },
		{ "(1 + 2) * (3 + (4 * 5))", 69.f },

		// Edge cases
		{ "1", 1.f },
		{ "(1)", 1.f },
		{ "1 * (2 - 2)", 0.f },
		{ "1 / 2", 0.5f },
	};

	std::vector<tx::csl::Command> commandBuffer(256);
	std::vector<float> constantBuffer(64);
	std::vector<float> variableBuffer(64);
	std::vector<float> registerFile(64);

	tx::csl::Evaluator::setRegisterFileMemory(registerFile);

	int passed = 0;
	int failed = 0;
	const float epsilon = 1e-4f;

	for (const auto& test : tests) {
		// reset buffers between runs
		std::fill(commandBuffer.begin(), commandBuffer.end(), tx::csl::Command{});
		std::fill(constantBuffer.begin(), constantBuffer.end(), 0.f);
		std::fill(registerFile.begin(), registerFile.end(), 0.f);

		tx::csl::Expression expr(commandBuffer, constantBuffer, variableBuffer);
		tx::csl::Compiler::compile(test.expression, expr);

		float result = tx::csl::Evaluator::evaluate(expr);
		bool ok = std::abs(result - test.expected) < epsilon;

		if (ok) {
			passed++;
			std::cout << "[PASS] " << test.expression << " = " << result << "\n";
		} else {
			failed++;
			std::cout << "[FAIL] " << test.expression
			          << " | expected: " << test.expected
			          << " | got: " << result << "\n";
		}
	}

	std::cout << "\n"
	          << passed << " passed, " << failed << " failed.\n";
	return failed == 0 ? 0 : 1;
}