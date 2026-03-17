#include <iostream>
#include <string>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

int main() {
	string input;
	// getline(cin, input);
	// input = R"({"name": "John", "age": 30})";
	// json in_json = json::parse(input);
	json in_json;
	cin >> in_json;

	json out_json = in_json;
	cout << out_json.dump() << endl;
	return 0;
}
