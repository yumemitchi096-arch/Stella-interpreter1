//Necessary libraries. (Completely C/C++ stdlib, no external)
#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <exception>
#include <sstream>
#include <cstdint>
#include <fstream>
#include <algorithm>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <atomic>
#include <utility>
//type aliases
using uint = std::uint32_t;
using uchar = std::uint8_t;
//types
class Stella {
	public:
		std::string r12, r13, r15;
};
Stella stella;

enum class device {
	windows,
	linux,
	android
};
//functions
void Interpreter(std::vector<std::size_t> parser, std::atomic<bool>& still);
void clear(uint num);
void detect(std::string& uwu, std::string declare1, std::string declare2, std::string& out);
void terminal();
void look(std::string a, std::string& out);
void inp_term(std::string a);
device inp_cons();
bool check_strawberry(std::string& checkable);
template <typename T>
std::vector<std::size_t> check_file(const T& inf);
void check_empty(std::vector<std::size_t> parser);
void add_device(device& w, std::string& r17, std::string& r13);
void work_thread(std::atomic<bool>& still);

//    --- MAIN FUNCTION ---
int main(int argc, char** argv) {
	std::set_terminate([](){
		std::cerr << "Terminated due to uncaught exception.";
		std::abort();
	});
	std::string r17 = "" , r18 = "";
	terminal();
	look(stella.r12, stella.r15);
	device w = inp_cons();
	inp_term(stella.r15);
	add_device(w, r17, stella.r13);
	std::ifstream inf(r17);
	std::vector<std::size_t> parser = check_file(inf);
	inf.close();
	clear(1);
	check_empty(parser);
	std::atomic<bool> still = true;
	//std::thread t1(work_thread, std::move(still));
	
	//t1.join();
}

/*
----------------------------------------------------------
        Function Declarations
----------------------------------------------------------
*/

//Main interpreter
void Interpreter(std::vector<std::size_t> parser, std::atomic<bool>& still) {
	std::size_t Instruction_pointer = 0, data = 0, jump = 0;
	std::vector<std::size_t> J = {}; //JMP vector
	std::vector<std::streamsize> A = {}; //Accumulator vector/Print vector
	std::vector<std::size_t> D = {}; //Data pointer
	std::vector<std::size_t> N = {}; // Negative pointer
	bool print = true;
	while (Instruction_pointer < (parser.size() - 1)) {
		data = parser.at(Instruction_pointer);
	switch(data) {
	case 0: break; //no-op
	case 1: { //Accumulation
		A.at(J.at(jump)) = D.at(J.at(jump));
	break;
	}
	case 2: {
		A.at(J.at(jump)) = D.at(J.at(data));
	break;
	}
	case 3: {
		A.at(J.at(jump)) = parser.at(J.at(jump));
		parser.at(J.at(jump)) = 0;
	break;
	}
	case 4: //exit
	case 5: {
		std::exit(data - 4);
	}
	case 6: {
		std::exit(D.at(J.at(jump)));
	}
	case 7: {
		data = parser.size() - 1;
	break;
	}
	case 8: { //to stop print
		print = false;
	break;
	}
	case 9: { //can't decide yet
		
	break;
	}
	default: {
		std::cerr << "Invalid instruction " << data << '\n';
		std::terminate();
	}
	}
	}
	if (print) {
		for (const char& a : A) {
			std::cout << a << std::flush;
		}
	}
	still.store(false);
}
//IDC if you think macros are bad.
#define IF_LOAD if (!still.load()) break;
void work_thread(std::atomic<bool>& still) {
	while(still.load()) {
		IF_LOAD
		std::cout << "Interpreting" << std::flush;
		IF_LOAD
		for(int k = 0; k < 5; ++k) {
			IF_LOAD
			std::cout << "." << std::flush;
		IF_LOAD	std::this_thread::sleep_for(std::chrono::seconds(1));
		}
		IF_LOAD
		std::cout << "\033[2J\033[H";
	}
}
//function declarations
void clear(uint num = 0) {
	std::cout << "\033[2J\033[H" << std::flush;
}
//This is to find where the file output is.
void detect(std::string& uwu, std::string declare1, std::string declare2, std::string& out) {
	auto it = std::search(uwu.begin(), uwu.end(), declare1.begin(), declare1.end());
   auto it2 = std::distance(uwu.begin(), it) + declare1.size();
   auto it3 = std::search(uwu.rbegin(), uwu.rend(), declare2.rbegin(), declare2.rend());
   auto it4 = std::abs(std::distance(uwu.rend(), it3)) - declare2.size();
     std::size_t k = static_cast<std::size_t>(it2);
     for (auto j = it2; j != it4; ++j) {
        out += uwu.at(k);
        ++k;
     }
}

void terminal() {
   std::cout << "Emilia v15 Terminal" << std::endl;
   bool terminal = true;
   std::string uwu = "";
   uint num = 10;
   
   std::vector<std::string> commands = {"--help", "--echo", "--stop"};
   std::string declare1 = "stella_interpreter++ -stdlang -O0 -w -std=emilia15 ";
   std::string declare2 = ".em -o ";
   while(terminal) {
      std::getline(std::cin, uwu);
      if (uwu.find(commands.at(0)) != std::string::npos) {
         std::cout << "--help:prints this message.\n--echo <\"string\">:prints whatever you input.\n--stop:exit the terminal without activating the interpreter.\nstella_interpreter++ -stdlang -O0 -w -std=emilia15 <filename.em> -o <output_command>" << std::endl;
         num += 5;
      } else if (uwu.find(commands.at(1) + " \"") != std::string::npos) {
         auto it = std::find(uwu.rbegin(), uwu.rend(), '\"');
         auto it2 = std::distance(uwu.rend(), it);
         std::string m = commands.at(1) + " \"";
         auto it3 = std::search(uwu.begin(), uwu.end(), m.begin(), m.end());
         auto it4 = std::distance(uwu.begin(), it3);
         it2 = std::abs(it2);
         it4 += 8;
         std::array<uchar, 6> backecho = {'t', '\"', 'b', 'r', '\'', 'a'};
         std::array<uchar, 6> printecho = {'\t', '\'', '\b', '\r', '\'', '\a'};
         bool cont = false;
         for (auto j = it4; j != it2 - 1; ++j) {
            for (uint z = 0; z < 5; ++z) {
            	if (uwu.at(j) == '\\' && uwu.at(j + 1) == backecho.at(z)) {
            		std::cout << printecho.at(z) << std::flush;
            		cont = true;
            		++j;
            		break;
            	}
            }
            if (cont == true) {
            	cont = false;
            	continue;
            }
            if (uwu.at(j) == '\\' && uwu.at(j + 1) == 'n') {
               std::cout << std::endl;
               ++j;
               continue;
            } else {
               std::cout << uwu.at(j) << std::flush;
            }
         }   
      } else if (uwu.find(commands.at(2)) != std::string::npos) {
      	clear();
      } else if (uwu.find(declare1) != std::string::npos && uwu.find(declare2) != std::string::npos) {
         std::string out;
         if (uwu.find(".em") == std::string::npos) std::terminate();
         detect(uwu,declare1,declare2,out);
         out += ".em";
         stella.r12 = uwu;
         stella.r13 = out;
         terminal = false;
      } else std::terminate();
   }
}

void look(std::string a, std::string& out) {
	std::string declare1 = "-o ";
	if (a.empty()) std::terminate();
	if (a.find("-o") != std::string::npos) {
		auto it = std::search(a.rbegin(), a.rend(), declare1.rbegin(), declare1.rend());
		auto it2 = std::distance(a.rend(), it);
		it2 = std::abs(it2);
		if ((a.size() - 3) == 0) std::terminate();
		for(auto j = it2; j < a.size(); ++j) {
			out += a.at(j);
		}
	}
}
void inp_term(std::string a) {
	std::string c = "./" + a, b;

	while(true) {
		std::getline(std::cin, b);
		if (b == c) return;
		if (b != c) std::terminate();
	}
}

device inp_cons() {
	std::string a;
	std::getline(std::cin, a);
	a.erase(std::remove_if(a.begin(), a.end(), [&](uchar c) { return std::isspace(c); }), a.end());
	if (a == "--windows") return device::windows;
	if (a == "--linux") return device::linux;
	if (a == "--android") return device::android;
	std::terminate();
}

bool check_strawberry(std::string& checkable) {
	if (checkable.empty()) std::terminate();
	std::array<uchar, 11> arr = {'S', 't', 'r', 'a', 'w', 'b', 'e', 'r', 'r', 'y', ' '};
	bool pass = true;
	for (unsigned int x = 0; x < arr.size(); ++x) {
		if (checkable.at(x) == arr.at(x)) pass &= true;
		else return false;
	}
	return true;
}

template <typename T>
std::vector<std::size_t> check_file(const T& inf) {
	if (!inf.is_open()) {
		std::cerr << "Input file not found.\n";
		std::terminate();
	}
	std::ostringstream ss;
	ss << inf.rdbuf();
	std::string content = ss.str();
	if (content.empty()) return {0};
	std::size_t pos = 0;
	std::vector<std::size_t> parser = {};
	parser.push_back(0);
	while (content.size() > 0) {
		if (content.at(0) == '\n') {
			parser.push_back(0);
		} else if (check_strawberry(content)) {
			++parser.at(parser.size() - 1);
			content.erase(content.begin(), content.begin() + 11);
		} else std::terminate();
	}
	return parser;
}
void check_empty(std::vector<std::size_t> parser) {
	if (parser.at(0) == 0 && parser.size() < 2) std::terminate();
}
void add_device(device& w, std::string& r17, std::string& r13) {
	const char* home = std::getenv("HOME");
	const char* USERPFP = std::getenv("USERPROFILE");
	switch(w) {
		case device::windows: {
			std::string windows = std::string(USERPFP) + "\\Emilia v15\\";
			r17 = windows + stella.r13;
			//r18 = windows + stella.r15;
		break;
		}
		case device::linux: {
			std::string linux = std::string(home) + "/Emilia v15/";
			r17 = linux + stella.r13;
			//r18 = linux + stella.r15;
		break;
		}
		case device::android: {
			std::string android = "/sdcard/Emilia v15/";
			r17 = android + stella.r13;
			//r18 = android + stella.r15;
		break;
		}
		default:
			std::terminate();	
	}
}
//I'm programming this shit in 1:43AM UTC+9 btw. I will send this to discord once I have wifi and because I don't have cppreference.com, I am dependent on using my memory which sucks because I have bad long-term memory. I literally just learnt std::expected 4 days ago and completely forgot about it after
//Please help me Strawberry. I need help Strawberry please. I literally cannot sleep help me. 
