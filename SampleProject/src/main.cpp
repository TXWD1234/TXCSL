#include "Project.hpp"
#include "tx/type_traits.hpp"
#include <vector>

// int main() {


// 	std::cin.ignore();
// 	std::cin.get();
// 	return 0;
// }

void clearScreen() {
	cout << "\033[2J\033[H";
}

static constexpr const char* separator = "_____________________________________________";

int main() {

	std::vector<tx::csl::Command> commandBuffer(256);
	std::vector<float> constantBuffer(64);
	std::vector<float> variableBuffer(64);

	std::vector<float> registerFile(64);
	tx::csl::Evaluator::setRegisterFileMemory(registerFile);

	tx::csl::Expression expr(
	    commandBuffer, constantBuffer, variableBuffer);
	
	std::string str;
	while (true) {
		cout << "Enter expression: \n";

		getline(cin, str);
		if (str.empty()) {
			cout << "No expression inputed. Press enter to continue.\n";
			cin.get();
			cout << separator << "\n\n";
			continue;
		}

		tx::csl::Compiler::compile(str, expr);
		float value = tx::csl::Evaluator::evaluate(expr);
		cout << value << endl;

		cin.get();
		cout << separator << "\n\n";
	}
}