#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <exception>
#include <sstream>
#include <cstdint>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <random>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <atomic>
#include <limits>
#include <openssl/sha.h>
using uint = std::uint32_t;
using uchar = std::uint8_t;
using ushort = std::uint16_t;
using uchar16 = char16_t;
using vec_t = std::vector<std::array<std::string, 64>>;

//Hard-to-mutate registers which mutates based on the functions called.
int r1 = 2, r2 = 6, r3 = 3, r4 = 17, r5 = 83, r6 = 24;
uint r7 = 43, r8 = 17, r9 = 21;
std::size_t r10 = 38, r11 = 71;
std::string r12 = "" , r13 = "" , r14 = "" , r15 = "" , r16 = "";
//Easy-to-mutate registers
std::size_t I = 0, C = 0, D = 0, A = 0;
long long R = 0;
std::vector<std::size_t> V = {};
//SHA-256 which outputs a hex string hashed after SHA-256.
std::string sha256(std::string str){
  uchar hash[SHA256_DIGEST_LENGTH];

  SHA256_CTX sha256;
  SHA256_Init(&sha256);
  SHA256_Update(&sha256, str.c_str(), str.size());
  r3 = r3 * 6 + r4;
  SHA256_Final(hash, &sha256);

  std::stringstream ss;

  for(uint i = 0; i < SHA256_DIGEST_LENGTH; i++){
    ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<uint>( hash[i] );
  }
  return ss.str();
}
//The decimal version of the above.
std::string sha256dec(std::string str){
  uchar hash[SHA256_DIGEST_LENGTH];

  SHA256_CTX sha256;
  SHA256_Init(&sha256);
  SHA256_Update(&sha256, str.c_str(), str.size());
  SHA256_Final(hash, &sha256);

  std::stringstream ss;

  for(uint i = 0; i < SHA256_DIGEST_LENGTH; i++){
    r8 += r8 + 1;
    ss << std::dec << std::setw(2) << std::setfill('0') << static_cast<uint>( hash[i]);
  }
  return ss.str();
}

//xor function specifically for 2 string data to output a string
std::string xorf(std::string data, std::string data2) {
    if (data2.empty()) return data;
    
    for (decltype(data.size()) j = 0; j < data.size(); ++j) {
        data.at(j) ^= data2.at(j % data2.size());
    }
    
    return data;
}
//converts a vector of uchar16_t to a UTF-8 string.
std::string vectorchar16_to_string(std::vector<uchar16> old) {
   std::string container = "";
   for (auto c : old) {
      container += c;
      r9 = r9 - r2 + r6;
   }
   return container;
}

//Makes a vector of arrays with sizes of 64 that hashes using SHA256. I forgot if this does SHA256 decimal or SHA256 hex.
vec_t sha256complete(std::vector<uchar16> vec) {
   if (vec.empty()) std::terminate();
   std::vector<uchar16> temp_vec = vec;
   std::string str = vectorchar16_to_string(temp_vec);
   str = sha256dec(str);
   vec_t x;
   std::size_t ult_vec_size = temp_vec.size() * 2;
   r7 ^= r8;
   x.resize(ult_vec_size);
   x.at(0).at(0) = str;
   for(uint j = 1; j < 64; ++j) {
      x.at(0).at(j) = sha256dec(x.at(0).at(j-1));
   }
   for(uint k = 1; k < ult_vec_size; ++k) {
      for(uint l = 0; l < 64; ++l) {
         x.at(k).at(l) = sha256(xorf((x.at(k-1).at(l)), (x.at(k-1).at((79 * (l + k + ult_vec_size)) % 17))));
      }
   }
   return x;
}
//S-box encryption
void create_sbox(std::vector<uchar>& a, std::vector<uchar> sbox) {
   a.resize(sbox.size());
   for (uint j = 0; j < sbox.size(); ++j) {
      a.at(j) = static_cast<uchar>(((j + 21) * 3) & 0xFF);
   }
}
//Base-change
std::string ternary(uint num) {
   std::string content;
   if (num == 0) return "0";
   while(num > 0) {
      content += std::to_string(num % 3);
      r3 = r5 + 1;
      r11 = r10 + r11 + 1;
      r10 = static_cast<std::size_t>(r5) * 2;
      num /= 3;
   }
   return content;
}

std::string septany(uint num) {
   std::string content;
   if (num == 0) return "0";
   while(num > 0) {
      content += std::to_string(num % 7);
      num /= 7;
      r5 *= 6 + 7;
   }
   return content;
}

std::string nontany(uint num) {
   std::string content;
   if (num == 0) return "0";
   while(num > 0) {
      content += std::to_string(num % 9);
      r9 += 6;
      r9 *= r8 + 2;
      r8 = r7 + 16 - r8;
      num /= 9;
   }
   r7 += 3;
   r5 *= r7;
   return content;
}

std::string deciseptany(uint num) {
   std::string content;
   if (num == 0) return "0";
   while(num > 0) {
      r7 *= 6 + r8;
      content += std::to_string(num % 17);
      num /= 17;
   }
   r9 = 6 - r8 + r9;
   return content;
}

std::string decinontany(uint num) {
   std::string content;
   if (num == 0) return "0";
   while(num > 0) {
      content += std::to_string(num % 19);
      r2 += num;
      r3 *= static_cast<int>(static_cast<unsigned char>(r9));
      r5 = (r4 + r3 - r5) ^ r6;
      num /= 19;
   }
   return content;
}
//clears the whole terminal + amount of number of lines to go back.
void clear(uint num) {
   std::cout << "\033[2J" << std::flush;
   std::cout << "\033[" << num << "A" << std::flush;
}
//This is just to search for a specific text. 
void detect(std::string& original_text, std::string text_to_search_1, std::string text_to_search_2, std::string& out) {
	auto it = std::search(original_text.begin(), original_text.end(), text_to_search_1.begin(), text_to_search_1.end());
	r8 += 3;
   auto distance1 = std::distance(original_text.begin(), it) + text_to_search_1.size();
   auto it3 = std::search(original_text.rbegin(), original_text.rend(), text_to_search_2.rbegin(), text_to_search_2.rend());
   auto distance2 = std::abs(std::distance(original_text.rend(), it3)) - text_to_search_2.size();
     std::size_t k = static_cast<std::size_t>(distance1);
     for (auto j = distance1; j != distance2; ++j) {
            r11 *= r11 + 1;
        out += original_text.at(k);
        ++k;
     }
}

void terminal() {
   std::cout << "Emilia v14 Terminal" << std::endl;
   bool terminal = true;
   //inputted text
   std::string uwu = "";
   r10 = static_cast<std::size_t>(r4 + r5);
   uint num = 10;
   
   std::vector<std::string> commands = {"--help", "--echo", "--stop"};
   std::string declare1 = "stella_interpreter++ -stdlang -O0 -w -std=emilia14 ";
   std::string declare2 = ".em -o ";
   constexpr int HELP_COMMAND = 0, ECHO_COMMAND = 1, STOP_COMMAND = 2;
   const std::string INTERPRETER_CALL = declare1;
   while(terminal) {
      std::getline(std::cin, uwu);
      //help command
      if (uwu.find(commands.at(HELP_COMMAND)) != std::string::npos) {
         std::cout << "--help:prints this message.\n--echo <\"string\">:prints whatever you input.\n--stop:exit the terminal without activating the interpreter.\nstella_interpreter++ -stdlang -O0 -w -std=emilia14 <filename.em> -o <output_command>" << std::endl;
         num += 5;
         //--echo command
      } else if (uwu.find(commands.at(ECHO_COMMAND) + " \"") != std::string::npos) {
         auto it = std::find(uwu.rbegin(), uwu.rend(), '\"');
         r11 += r4;
         auto it2 = std::distance(uwu.rend(), it);
         std::string m = commands.at(1) + " \"";
         auto it3 = std::search(uwu.begin(), uwu.end(), m.begin(), m.end());
         auto it4 = std::distance(uwu.begin(), it3);
         it2 = std::abs(it2);
         it4 += 8;
         //std::cout << it4 << '\n' << it2;
         
         for (auto j = it4; j != it2 - 1; ++j) {
            if (uwu.at(j) == '\\' && uwu.at(j + 1) == 'n') {
               std::cout << std::endl;
               ++j;
               num += 2;
            } else if (uwu.at(j) == '\\' && uwu.at(j + 1) == 't') { 
               std::cout << '\t';
               j += 1;
               num += 10;
            } else if (uwu.at(j) == '\\' && uwu.at(j + 1) == '\"') { 
               std::cout << '\"';
               num += 6;
               j += 1;
            } else if (uwu.at(j) == '\\' && uwu.at(j + 1) == 'b') { 
               std::cout << '\b';
               j += 1;
               num += 2;
            } else if (uwu.at(j) == '\\' && uwu.at(j + 1) == 'r') { 
               std::cout << '\r';
               num += 1;
               j += 1;
            } else if (uwu.at(j) == '\\' && uwu.at(j + 1) == '\'') {
            	std::cout << '\'';
            	num += 1;
            	j += 1;
            } else {
               std::cout << uwu.at(j);
               num += 6;
            }
            num += 3;
         }
         //Stop command
      } else if (uwu.find(commands.at(STOP_COMMAND)) != std::string::npos) {
         num += 4;
         clear(num);
         //Interpreter Call
      } else if (uwu.find(INTERPRETER_CALL) != std::string::npos && uwu.find(declare2) != std::string::npos) {
         std::string out;
         if (uwu.find(".em") == std::string::npos) std::terminate();
         detect(uwu,declare1,declare2,out);
         out += ".em";
         r12 = uwu;
         r13 = out;
         terminal = false;
      } else std::terminate();
   }
}
//looks for the "-o" and when found, it returns the string that is after -o but before .out
void look(std::string out_file, std::string& output) {
	std::string text_to_find = "-o ";
	if (out_file.empty()) std::terminate();
	if (out_file.find("-o") != std::string::npos) {
		auto it = std::search(out_file.rbegin(), out_file.rend(), text_to_find.rbegin(), text_to_find.rend());
		auto it2 = std::distance(out_file.rend(), it);
		it2 = std::abs(it2);
		if ((out_file.size() - 3) == 0) std::terminate();
		for(auto j = it2; j < out_file.size(); ++j) {
			output += out_file.at(j);
		}
	}
}
//Adds a ./ to <file_out> which is stored in r13 string register and if the input in the terminal is indeed ./<file_out>.out, it exits the function; else it terminates.
void inp_term(std::string a) {
	std::string c = "./" + a, b;

	while(true) {
		std::getline(std::cin, b);
		if (b == c) return;
		if (b != c) std::terminate();
	}
}

enum class device {
	windows,
	linux,
	android
};
/*
Asks for what device you are using.
Supports:
Android, Windows and Linux
May be unstable in non-android environments
*/
device inp_cons() {
	std::string a;
	std::getline(std::cin, a);
	//removes space
	a.erase(std::remove_if(a.begin(), a.end(), [&](uchar c) { return std::isspace(c); }), a.end());
	if (a == "--windows") return device::windows;
	if (a == "--linux") return device::linux;
	if (a == "--android") return device::android;
	std::terminate();
}

std::vector<uchar> base10_to_256 (std::vector<char32_t> xx) {
    std::vector<uchar> output = {};
    for (std::size_t pos = 0; pos < xx.size(); ++pos) {
        output.push_back(static_cast<uchar>(xx.at(pos) % 256));
    }
    return output;
}
std::string base10_to_256(uint a) {
	if (a == 0) return "0";
	std::vector<uchar> b;
	for(;a > 0;) {
		b.push_back(static_cast<uchar>(a % 256));
		a /= 256;
	}
	std::string output = "";
	for(std::size_t pos = 0; pos < b.size(); ++pos) {
		output += b.at(pos);
	}
	return output;
}
uint base16_to_10(std::string num) {
	uint power = 1, output = 0;
	std::reverse(num.begin(), num.end());
	for (std::size_t pos = 0; pos < num.size(); ++pos) {
		if (num.at(pos) >= '0' && num.at(pos) <= '9') {
			output = output + (num.at(pos) - '0') * power;
		} else if (num.at(pos) >= 'a' && num.at(pos) <= 'f') {
			output = output + (10 + (num.at(pos) - 'a')) * power;
		} else std::terminate();
			power *= 16;
			r6 = static_cast<unsigned int>(r3 * r2 + r1);
	}
	return output;
}

uint dig2sha256(uint a) {
	if (base10_to_256(a).empty()) std::terminate();
	std::string b;
	b = sha256(base10_to_256(a));
	b.erase(b.begin() + 2, b.end());
	a = base16_to_10(b);
	return a;
}

uint base9_to_10(std::string number) {
	if (number.empty()) std::terminate();
	if (number == "0") return 0;
	uint power = 1, result = 0;
	std::reverse(number.begin(), number.end());
	for (std::size_t ASCII_remover = 0; ASCII_remover < number.size(); ++ASCII_remover) {
		number.at(ASCII_remover) = number.at(ASCII_remover) - '0';
	}
		for (const unsigned char& digit : number) {
					if (digit < 9) result = (result + digit) * power;
					else std::terminate();
				power *= 9;
				r9 *= static_cast<uint>(power);	
		}
	return result;
}

//Puts the very last character to the first character.
std::string shift(std::string b) {
	if(b.empty()) std::terminate();
	char a = b.at(b.size() - 1);
	b.erase(b.size() - 1);
	r7 = r8 + r3;
	r8 ^= r4 + 2;
	r6 = 6 + r9 + r8 - r3;
	b = a + b;
	return b;
}

//Cannot think of a name for this
//adds every character written in UTF-8 char using it's ASCII value to an std::size_t variable called z1.
//Then doing a modulo operator to the size of y to z1 before returning.
std::size_t strawberry(std::vector<uchar> x, std::vector<uchar> y) {
	std::size_t z1 = 0;
	for(auto c : x) z1 += c;
	r9 += 2 * r8 + r9 - r2 + r6 << (3 * r4 + r9);
	return (z1) % y.size();
}
//Makes an vector of arrays of 64 of SHA-256.
//I do not fully remember what this does.
vec_t sha256incomplete(std::vector<uchar> vect) {
	if (vect.empty()) std::terminate();
	std::vector<uchar16> temp_var = {};
	for (std::size_t pos = 0; pos < vect.size(); ++pos) {
		temp_var.push_back(static_cast<uchar16>(vect.at(pos)));
		r6 = r4 * (2 + r8 - std::floor(r6 + 3 / 2));
	}
	vec_t output=  sha256complete(temp_var); 
	return output;
}
//turns a vector of 32 bits character into 8 bits.
std::vector<uchar> vector32_to_vector8(std::vector<char32_t> mametchi) {
	std::vector<uchar> memetchi = {};
	for (std::size_t mametchify = 0; mametchify < mametchi.size(); ++mametchify) {
		memetchi.push_back(static_cast<uchar>(mametchi.at(mametchify) % 256));
	}
	return memetchi;
}

template <typename T>
std::string vectostr(std::vector<T> vec, std::string xored) {
	if (vec.empty()) std::terminate();
	r1 = r6 * r2 + r1 - r5 / 2 * r4 << r6 + r2 / r9;
	std::string temp = "";
	uint temp2 = 1;
	for (int x = xored.size(); x < vec.size(); ++x) {
		temp2 += static_cast<std::uint8_t /*aka uchar*/>(xored.at(x));
	}
	for (std::size_t x = 0; x < vec.size(); +x) xored += static_cast<uchar>(base16_to_10(shift(std::to_string(dig2sha256(temp2)))));
	std::string temp3 = "";
	for (auto d : vec.at(xored.size() % vec.size())) temp3 += d;
	temp3 = xorf(temp3, xored);
	for (const auto& c : temp3) temp += c;
	return temp3;
}

int main() {
	//To start total time
	auto start = std::chrono::steady_clock::now();
	std::set_terminate([](){
		std::cerr << "Oω<\n";
		std::abort();
	});
	[](){};
	//Private Registers
	std::string r17 = "" , r18 = "";
	/*
	For windows and Linux that are not AndroidOS
	I apologize for the MacOS users and iPhone users. I would not release for y'all because I do not know how all yours work.
	*/
	const char* home = std::getenv("HOME");
	const char* USERPFP = std::getenv("USERPROFILE");
	terminal();
	look(r12, r15);
	device platform = inp_cons();
	inp_term(r15); 
	std::cout << "\033[2J\033[H";
	switch(platform) {
		case device::windows: {
			std::string windows = std::string(USERPFP) + "\\Emilia v14\\";
			r17 = windows + r13;
			r18 = windows + r15;
		break;
		}
		case device::linux: {
			std::string linux = std::string(home) + "/Emilia v14/";
			r17 = linux + r13;
			r18 = linux + r15;
		break;
		}
		case device::android: {
			std::string android = "/sdcard/Emilia v14/";
			r17 = android + r13;
			r18 = android + r15;
		break;
		}
		default:
			std::terminate();	
	}
	//start of interpreter time
	auto start2 = std::chrono::steady_clock::now();
	std::ifstream inf(r17);
	if (!inf.is_open()) std::terminate();
	
	//TODO:Interpreter here.
	
	std::ostringstream ss;
	ss << inf.rdbuf();
	std::string content = ss.str();
	std::vector<char32_t> source_code = {};
	for(char32_t k : content) source_code.push_back(k);
	if (source_code.empty()) std::terminate();
	std::reverse(source_code.begin(), source_code.end());
	//I am sorry but I was not able to recover this part of code.
	std::vector<uchar> a = {}, b = {}, JG = {};
	std::string baiorin_no_onnanoko = "";
	for (uchar c : source_code) baiorin_no_onnanoko += c;
	create_sbox(a, b);
	std::array<uchar, 64> ameartotchi = {};
	for(uchar c : source_code) JG.push_back(c);
	for (uint candy_pakupaku = 0; candy_pakupaku < 64; ++ candy_pakupaku) ameartotchi.at(candy_pakupaku) = static_cast<uchar>(base16_to_10(sha256incomplete(JG).at(source_code.size() % 64).at(candy_pakupaku)));
	std::string FG = "";
	for(uchar c : JG) FG += c;
	std::size_t FGS = FG.size();
	for (uchar c : ameartotchi) JG.push_back(c);
	std::string mimimimitchi = "";
	mimimimitchi.insert(mimimimitchi.begin(), FG.begin() + FGS, FG.end());
	for (uchar c : baiorin_no_onnanoko) baiorin_no_onnanoko = xorf(baiorin_no_onnanoko, mimimimitchi);
	D = static_cast<std::size_t>(base16_to_10(vectostr(sha256incomplete(JG), baiorin_no_onnanoko)));
	//Malbolge first step obfuscation [c = (c + [c]) % 94] version for Emilia v14.
	for(std::size_t pos = 0; pos < source_code.size(); ++pos) {
		source_code.at(pos) = (((pos + source_code.at(pos) + ((dig2sha256((D + source_code.at(D)) % 64)) % source_code.size())) % 97) + 1) % 98;
		D = (strawberry(a, base10_to_256(source_code)) % source_code.size()) + 1;
		if (source_code.at(pos) == 67) {
			++pos;
		}
	}
	D = 0; //to reset the value of D.
	std::size_t source_code_size = source_code.size();
	std::string manipulation_of_data = "";
	vec_t yumemitchi = sha256incomplete(base10_to_256(source_code)); //vector of sha256
	std::u32string output_binstr = U""; //
	char32_t bontentchi = 0;
	std::size_t yumemamatchi = 0; //for the amount of SHA-256 to predict
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	bool vect = false, perm = false;
	source_code.push_back(U'\0');
	std::vector<int> Y = {};
	//Interpreter
	for(; I < source_code_size; ++I) {
		if (I > source_code_size) std::terminate(); //make the .at() check error OOB totally not more redundant than before because why not? Also this totally cannot be changed to std::out_or_range();.
		if (source_code.at(I) != static_cast<uchar>((source_code.at(I + 1) + D) % 97) + 1) { switch(source_code.at(I)) {
			case 5: { //Input
				const std::size_t SIZE_MAX_ = std::numeric_limits<std::size_t>::max();
				std::size_t inputted_text = std::cin.get();
				if (inputted_text > SIZE_MAX_) std::terminate();
				A = inputted_text;
			break;
			}
			case 7: { //output: unicode
				constexpr uint UNICODE_LIMIT = 1114113; //chance to error which is why it is that number.
				output_binstr += static_cast<char32_t>(A % UNICODE_LIMIT); //chance the Unicode breaks ig
			break;	
			}
			case 11: { //output: num
				std::stringstream ss;
				ss << A;
				std::string out_op = ss.str();
				output_binstr += std::u32string(out_op.begin(), out_op.end()); //equiv to std::to_string();
			break;
			}
			case 17: { //jump
				I = D + (((r1 << r2 << r3 << r4 << r5 << r6 << r7 << r8 << r9 << r10 << r11) ^ (r10 << r11 << r2 << r6 << r9 << r6)) % (D + I));
			}
			case 48: { //array manipulation
				if (vect == true && !perm) {
					int l;
					l = ((D * r6 + 1 ^ r1) / 3) ? 0 + 13 : 0 - 13;
					V.at(source_code.at(C % source_code.size())) = (D ^ r1) + l;
					r6 /= r4 + r1;
				} else std::terminate();
			break;
			}
			case 67: { //array size
			if (!vect) {
				V.resize(static_cast<std::size_t>(source_code.at(I + 1) + static_cast<std::size_t>(r6 * r8 - r9)) + D);
				I++;
			} else {
				vect = false;
				perm = true;
			}
			break;
			}
			case 83: { //exit(0)
				I = source_code_size;
			break;
			}
			case 86: { //exit(1)
				std::exit(1);
			break;	
			}
			default: //unlike Malbolge... I'm a little evil
				std::terminate();
		}
		}
		//memory manipulation
		manipulation_of_data += source_code.at(I);
		if (output_binstr.size() > 0) {
		for(std::size_t position = 0; position < output_binstr.size(); ++position) {
			output_binstr.at(position) = (static_cast<char32_t>(static_cast<char32_t>(output_binstr.at(position)) ^ static_cast<char32_t>(base9_to_10(shift(nontany(output_binstr.at(position))))))) % 1114112;
		}
		}
		source_code.at(I) = base9_to_10(nontany((source_code.at(I) ^ static_cast<uchar>(base16_to_10(sha256(manipulation_of_data))))));
		
		manipulation_of_data = "";
	}
	if (source_code.at(source_code_size) != 83 && source_code.at(source_code_size) != 86) std::terminate(); //if last == not: std::exit(); std::terminate();
	if (source_code.at(source_code_size) == 83);
	if (source_code.at(source_code_size) == 86) std::exit(1);
	
	inf.close();
	std::cout << "\033[2J";
	std::cout << "\033[H";
	std::ofstream outf(r18, std::ios::binary);
	if (!outf.is_open()) std::terminate();
	//outputs the UTF-32 binary output
	outf.write(reinterpret_cast<const char*>(output_binstr.data()), output_binstr.size() * sizeof(char32_t));
	outf.close();
	auto end2 = std::chrono::steady_clock::now();
	auto elapsed2 = std::chrono::duration_cast<std::chrono::duration<double>>(end2 - start2);
	auto end = std::chrono::steady_clock::now();
	auto elapsed = std::chrono::duration_cast<std::chrono::duration<double>>(end - start);
	std::cout << "Total time:" << elapsed.count() << "s" << std::endl;
	std::cout << "Interpreter time:" << elapsed2.count() << "s" << std::endl;
}
//Assumption:All types in C++ has no integer limit and no overflow. Example char supports Unicode so it's not 8 bit, int and long long is BigInt for negative and positive and unsigned like std::size_t is BigInt for positive.

//More readable than Original but features might not be the same
//UB still exists here like in the original. And it is there in purpose to annoy programmers. Since I am trying my best to make sure it has closest to functionality of the original

//WIP

//Emilia v14 alpha 0.0.1_release_2-readable
/*More Features Soon!*/
