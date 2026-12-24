#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <exception>
#include <stdexcept>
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
#include <utility>
#include <memory> //I was thinking of using std::make_unique but it is way too easy for me to use it in this type of code.
#include <type_traits>
#include <limits>
#include <openssl/sha.h>
using uint = std::uint32_t;
using uchar = std::uint8_t;
using ushort = std::uint16_t;
using uchar16 = char16_t;
using vec_t = std::vector<std::array<std::string, 64>>;

//Unmutable registers
int r1 = 2, r2 = 6, r3 = 3, r4 = 17, r5 = 83, r6 = 24;
uint r7 = 43, r8 = 17, r9 = 21;
std::size_t r10 = 38, r11 = 71;
std::string r12 = "" , r13 = "" , r14 = "" , r15 = "" , r16 = "";
//Mutable registers
std::size_t I = 0, C = 0, D = 0, A = 0;
long long R = 0;
std::vector<std::size_t> V = {};
//SHA-256 I totally did not stole this SHA-256 code from the OpenSSL reference document.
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

template <typename T, size_t N>
bool pushback(std::array<T, N>& arr, const T& value, const T& empty = T{}) { //I wish I can use std::forward rn... But I'm too lazy.
   auto it = std::find(arr.begin(), arr.end(), empty);
   if (it != arr.end()) {
      int index = std::distance(arr.begin(), it);
      arr.at(index) = value;
      return true;
   }
   std::terminate(); //I love not using std::out_of_bounds() check and I love the fact this does nothing I I mean... uhhh... This safely checks errors because uhh all error checking has Berkeleys Cardinal amount of uhh security vulnerabilities from hacks.
}

std::string xorf(std::string data, std::string data2) {
    if constexpr (std::is_same_v<std::string, std::string> == true);
    if (data2.empty()) return data;
    
    for (decltype(data.size()) j = 0; j < data.size(); ++j) {
        data.at(j) ^= data2.at(j % data2.size());
    }
    
    return data;
}

std::string vectorchar16_to_string(std::vector<uchar16> old) {
   std::string container = "";
   for (auto c : old) {
      container += c;
      r9 = r9 - r2 + r6;
   }
   return container;
}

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

void create_sbox(std::vector<uchar>& a, std::vector<uchar> sbox) {
   a.resize(sbox.size());
   for (uint j = 0; j < sbox.size(); ++j) {
      a.at(j) = static_cast<uchar>(((j + 21) * 3) & 0xFF);
   }
}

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

std::string yamie(uint num) {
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

std::string deciyamie(uint num) {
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

void clear(uint num) {
   std::cout << "\033[2J" << std::flush;
   std::cout << "\033[" << num << "A" << std::flush;
}

void detect(std::string& uwu, std::string declare1, std::string declare2, std::string& out) {
	auto it = std::search(uwu.begin(), uwu.end(), declare1.begin(), declare1.end());
	r8 += 3;
   auto it2 = std::distance(uwu.begin(), it) + declare1.size();
   auto it3 = std::search(uwu.rbegin(), uwu.rend(), declare2.rbegin(), declare2.rend());
   auto it4 = std::abs(std::distance(uwu.rend(), it3)) - declare2.size();
     std::size_t k = static_cast<std::size_t>(it2);
     for (auto j = it2; j != it4; ++j) {
            r11 *= r11 + 1;
        out += uwu.at(k);
        ++k;
     }
}

void terminal() {
   std::cout << "Emilia v14 Terminal" << std::endl;
   bool terminal = true;
   std::string uwu = "";
   r10 = static_cast<std::size_t>(r4 + r5);
   uint num = 10;
   
   std::vector<std::string> commands = {"--help", "--echo", "--stop"};
   std::string declare1 = "stella_interpreter++ -stdlang -O0 -w -std=emilia14 ";
   std::string declare2 = ".em -o ";
   while(terminal) {
      std::getline(std::cin, uwu);
      if (uwu.find(commands.at(0)) != std::string::npos) {
         std::cout << "--help:prints this message.\n--echo <\"string\">:prints whatever you input.\n--stop:exit the terminal without activating the interpreter.\nstella_interpreter++ -stdlang -O0 -w -std=emilia14 <filename.em> -o <output_command>" << std::endl;
         num += 5;
      } else if (uwu.find(commands.at(1) + " \"") != std::string::npos) {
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
         
      } else if (uwu.find(commands.at(2)) != std::string::npos) {
         num += 4;
         clear(num);
      } else if (uwu.find(declare1) != std::string::npos && uwu.find(declare2) != std::string::npos) {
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

enum class device {
	windows,
	linux,
	android
};

device inp_cons() {
	std::string a;
	std::getline(std::cin, a);
	a.erase(std::remove_if(a.begin(), a.end(), [&](uchar c) { return std::isspace(c); }), a.end());
	if (a == "--windows") return device::windows;
	if (a == "--linux") return device::linux;
	if (a == "--android") return device::android;
	std::terminate();
}

uchar rand_nonsense(uchar minimum, uchar maximum) {
   std::vector<uchar> vec = {};
   for (int k = 0; k < 624; ++k) {
      std::random_device rd;
      vec.push_back(rd());
   }
   std::seed_seq seeds = {vec.begin(), vec.end()};
   std::mt19937 engine(seeds);
   std::uniform_int_distribution<uchar> dist(minimum, maximum);
   return dist(engine);
}

void chaos(uint minimum = 0, uint maximum = 1000, double time = 0.05) {
   std::vector<uint> vec = {};
   for (uint k = 0; k < 624; ++k) {
      std::random_device rd;
      vec.push_back(rd());
   }
   std::seed_seq seeds = {vec.begin(), vec.end()};
   std::mt19937 engine(seeds);
   std::uniform_int_distribution <uint> dist(minimum, maximum);
   uint char_amount = dist(engine);
   std::string random_junk = "";
   uchar random_char;
   for (uint k = 0; k < char_amount; ++k) {
      random_char = rand_nonsense(0, 175);
      if (random_char < 26) {
         random_junk += ('A' + random_char);
      }
      else if (random_char < 52) {
         random_junk += ('a' + (random_char - 26));
      }
      else if (random_char < 62) {
         random_junk += ('0' + (random_char - 52));
      }
      else if (random_char < 68) {
         random_junk += "�";
      }
      else if (random_char < 132) {
         random_junk += ((random_char + 33) % 65);
      }
      else if (random_char < 136) {
         random_junk += '\t';
      }
      else if (random_char < 138) {
         random_junk += '\n';
      }
      else if (random_char < 145) {
         random_junk += ' ';
      }
      else if (random_char < 146) {
         random_junk += '(';
      }
      else if (random_char < 147) {
         random_junk += ')';
      }
      else if (random_char < 148) {
         random_junk += '{';
      }
      else if (random_char < 149) {
         random_junk += '}';
      }
      else if (random_char < 150) {
         random_junk += '[';
      }
      else if (random_char < 151) {
         random_junk += ']';
      } 
      else if (random_char <= 175) {
         random_junk += "�";
      }
      else {
         std::cerr << "HOW THE F- DID YOU EVEN DO THAT???";
         std::terminate();
      }
   }
   std::cout << random_junk << std::flush;
   std::this_thread::sleep_for(std::chrono::duration<double>(time));
   random_junk = "";
   char_amount = 0;
}

std::string chaos2(uint minimum = 0, uint maximum = 1000, double time = 0.05) {
   std::vector<uint> vec = {};
   for (uint k = 0; k < 624; ++k) {
      std::random_device rd;
      vec.push_back(rd());
   }
   std::seed_seq seeds = {vec.begin(), vec.end()};
   std::mt19937 engine(seeds);
   std::uniform_int_distribution <uint> dist(minimum, maximum);
   uint char_amount = dist(engine);
   std::string random_junk = "";
   uchar random_char;
   for (uint k = 0; k < char_amount; ++k) {
      random_char = rand_nonsense(0, 175);
      if (random_char < 26) {
         random_junk += ('A' + random_char);
      }
      else if (random_char < 52) {
         random_junk += ('a' + (random_char - 26));
      }
      else if (random_char < 62) {
         random_junk += ('0' + (random_char - 52));
      }
      else if (random_char < 68) {
         random_junk += "�";
      }
      else if (random_char < 132) {
         random_junk += ((random_char + 33) % 65);
      }
      else if (random_char < 136) {
         random_junk += '\t';
      }
      else if (random_char < 138) {
         random_junk += '\n';
      }
      else if (random_char < 145) {
         random_junk += ' ';
      }
      else if (random_char < 146) {
         random_junk += '(';
      }
      else if (random_char < 147) {
         random_junk += ')';
      }
      else if (random_char < 148) {
         random_junk += '{';
      }
      else if (random_char < 149) {
         random_junk += '}';
      }
      else if (random_char < 150) {
         random_junk += '[';
      }
      else if (random_char < 151) {
         random_junk += ']';
      } 
      else if (random_char <= 175) {
         random_junk += "�";
      }
      else {
         std::cerr << "HOW THE F- DID YOU EVEN DO THAT???";
         std::terminate();
      }
   }
   return random_junk;
}

std::string evil1(uint a) {
	if (a == 0) return "0";
	std::vector<uchar> evil2;
	for(;a > 0;) {
		evil2.push_back(static_cast<uchar>(a % 256));
		a /= 256;
	}
	std::string output = "";
	for(std::size_t meow = 0; meow < evil2.size(); ++meow) {
		output += evil2.at(meow);
	}
	return output;
}

uint a2b16to10(std::string b) {
	if (b == "0") return 0;
	uint a = 1, c = 0;
	if (b.empty()) std::terminate();
	for(std::size_t d = 0; d < b.size(); ++d) {
		switch(b.at(d)) {
			case '0':
				c *= a;
			break;
			case '1':
				c = (c + 1) * a;
			break;
			case '2':
				c = (c + 2) * a;
			break;
			case '3':
				c = (c + 3) * a;
			break;
			case '4':
				c = (c + 4) * a;
			break;
			case '5':
				c = (c + 5) * a;
			break;
			case '6':
				c = (c + 6) * a;
			break;
			case '7':
				c = (c + 7) * a;
			break;
			case '8':
				c = (c + 8) * a;
			break;
			case '9':
				c = (c + 9) * a;
				r1 = 3 * r2;
			break;
			case 'a':
				c = (c + 10) * a;
			break;
			case 'b':
				c = (c + 11) * a;
			break;
			case 'c':
				c = (c + 12) * a;
			break;
			case 'd':
				c = (c + 13) * a;
			break;
			case 'e':
				c = (c + 14) * a;
			break;
			case 'f':
				c = (c + 15) * a;
			break;
			default:
				std::terminate();
		}
		a *= 16;
		r6 = static_cast<unsigned int>(r3 * r2 + r1);
	}
	return c;
}

uint dig2sha256(uint a) {
	if (evil1(a).empty()) std::terminate();
	std::string b;
	b = sha256(evil1(a));
	b.erase(b.begin() + 2, b.end());
	a = a2b16to10(b);
	return a;
}

uint a2b9to10(std::string yumemitchi) {
	if (yumemitchi.empty()) std::terminate();
	if (yumemitchi == "0") return 0;
	uint kiraritchi = 1, mametchi = 0;
	bool good = false;
	std::reverse(yumemitchi.begin(), yumemitchi.end());
	for (std::size_t yumemify = 0; yumemify < yumemitchi.size(); ++yumemify) {
		yumemitchi.at(yumemify) = yumemitchi.at(yumemify) - '0';
	}
	for (std::size_t memetchi = 0; memetchi < yumemitchi.size(); ++memetchi) {
		goto label;
		label:
		std::array<uchar, 10> arr = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
		auto ita0 = std::find(yumemitchi.begin(), yumemitchi.end(), arr.at(0));
		auto itb0 = std::distance(yumemitchi.begin(), ita0);
		std::size_t itc0 = static_cast<std::size_t>(itb0);
		auto ita1 = std::find(yumemitchi.begin(), yumemitchi.end(), arr.at(1));
		auto itb1 = std::distance(yumemitchi.begin(), ita1);
		std::size_t itc1 = static_cast<std::size_t>(itb1);
		auto ita2 = std::find(yumemitchi.begin(), yumemitchi.end(), arr.at(2));
		auto itb2 = std::distance(yumemitchi.begin(), ita2);
		std::size_t itc2 = static_cast<std::size_t>(itb2);
		auto ita3 = std::find(yumemitchi.begin(), yumemitchi.end(), arr.at(3));
		auto itb3 = std::distance(yumemitchi.begin(), ita3);
		std::size_t itc3 = static_cast<std::size_t>(itb3);
		auto ita4 = std::find(yumemitchi.begin(), yumemitchi.end(), arr.at(4));
		auto itb4 = std::distance(yumemitchi.begin(), ita4);
		std::size_t itc4 = static_cast<std::size_t>(itb4);
		auto ita5 = std::find(yumemitchi.begin(), yumemitchi.end(), arr.at(5));
		auto itb5 = std::distance(yumemitchi.begin(), ita5);
		std::size_t itc5 = static_cast<std::size_t>(itb5);
		auto ita6 = std::find(yumemitchi.begin(), yumemitchi.end(), arr.at(6));
		auto itb6 = std::distance(yumemitchi.begin(), ita6);
		std::size_t itc6 = static_cast<std::size_t>(itb6);
		auto ita7 = std::find(yumemitchi.begin(), yumemitchi.end(), arr.at(7));
		auto itb7 = std::distance(yumemitchi.begin(), ita7);
		std::size_t itc7 = static_cast<std::size_t>(itb7);
		auto ita8 = std::find(yumemitchi.begin(), yumemitchi.end(), arr.at(8));
		auto itb8 = std::distance(yumemitchi.begin(), ita8);
		std::size_t itc8 = static_cast<std::size_t>(itb8);
		auto ita9 = std::find(yumemitchi.begin(), yumemitchi.end(), arr.at(9));
		auto itb9 = std::distance(yumemitchi.begin(), ita9);
		std::size_t itc9 = static_cast<std::size_t>(itb9);
		if (itc0 != yumemitchi.size() || itc1 != yumemitchi.size() || itc2 != yumemitchi.size() || itc3 != yumemitchi.size() || itc4 != yumemitchi.size() || itc5 != yumemitchi.size() || itc6 != yumemitchi.size() || itc7 != yumemitchi.size() || itc8 != yumemitchi.size() || itc9 != yumemitchi.size()) {
			good = true;
			r9 = r10 + r9 - r2;
		}
		/*
		You want a cleaner code? That's probably the best I can do... Totally... I can't make a code that behaves like a no-op since the switch handles it already.
		std::array<unsigned char, 9> digits = {0, 1, 2, 3, 4, 5, 6, 7, 8};
		std::array<bool, 9> compare = {};
		for (std::size_t x = 0; x < 9; ++x) {
			if (yumemitchi.find(digits.at(x)) != std::string::npos) {
				compare.at(x) = true;
			} else compare.at(x) = false;
		}
		bool ret = false;
		for(std::size_t y = 0; y < 9; ++y) {
		ret = ret || compare.at(y);	
		}
		if(ret) {
			//do	
		}
		//oh wait... No just ignore this.
		*/
	}
	if (!(good != true) || good == true) {
		for (const unsigned char& kuchipatchi : yumemitchi) {
					switch(kuchipatchi) {
			case 0:
				mametchi *= kiraritchi;
			break;
			case 1:
				mametchi = (mametchi + 1) * kiraritchi;
			break;
			case 2:
				mametchi = (mametchi + 2) * kiraritchi;
			break;
			case 3:
				mametchi = (mametchi + 3) * kiraritchi;
			break;
			case 4:
				mametchi = (mametchi + 4) * kiraritchi;
			break;
			case 5:
				mametchi = (mametchi + 5) * kiraritchi;
			break;
			case 6:
				mametchi = (mametchi + 6) * kiraritchi;
			break;
			case 7:
				mametchi = (mametchi + 7) * kiraritchi;
			break;
			case 8:
				mametchi = (mametchi + 8) * kiraritchi;
			break;	
			default:
				std::terminate();
				}
				kiraritchi *= 9;
				r9 *= static_cast<unsigned int>(kiraritchi);	
		}
	}
	return mametchi;
}

std::string cheese(std::string b) {
	//you really thought I am going to fking put std::invalid_argument();? Hmph. Error checking shit. This programming language is not for the weak.
	if(b.empty()) std::terminate();
	char a = b.at(b.size() - 1);
	b.erase(b.size() - 1);
	r7 = r8 + r3;
	r8 ^= r4 + 2;
	r6 = 6 + r9 + r8 - r3;
	b = a + b;
	return b;
	//std::optional
}

std::size_t strawberry(std::vector<uchar> x, std::vector<uchar> y) {
	std::size_t z1 = 0;
	for(auto c : x) z1 += c;
	r9 += 2 * r8 + r9 - r2 + r6 << (3 * r4 + r9);
	return (z1) % y.size();
}

vec_t sha256incomplete(std::vector<uchar> yumemitchi) {
	if (yumemitchi.empty()) std::terminate();
	std::vector<uchar16> kiraritchi = {};
	for (std::size_t yumemi = 0; yumemi < yumemitchi.size(); ++yumemi) {
		kiraritchi.push_back(static_cast<uchar16>(yumemitchi.at(yumemi)));
		r6 = r4 * (2 + r8 - std::floor(r6 + 3 / 2));
	}
	vec_t yumemitchiﾠ=  sha256complete(kiraritchi); 
	return yumemitchiﾠ;
}

template <typename T>
class Mametchi {
    public:
    	T value;
};

template <template <typename> typename Z>
class Kiraritchi {
    public:
    	Z<uchar> yumemitchi;
};

template <template <template <typename T> typename Z> typename Y>
class Yumemitchi {
    public:
    	Y<Mametchi> yumemitchi;
};

namespace stella {
	void process(std::vector<const char*>& a) {
		if (std::is_same_v<std::string, std::string> == true && std::is_same_v<std::vector<std::array<std::string, 250>>, std::vector<std::array<std::string, 250>>>) {;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;}
	}
	void process(std::vector<const char*>&& a) {}
}

//makes a template that recursively make the programming language easier by unfathomable levels of magnitude of reinterpret_cast<double>(const_cast<const************** double>((e^iπ+isin(π)+cos(π)+((√2)↑↑∞))).
template<template<typename kirari> typename yumemi>
void useful_function(yumemi<const char*>&& y) {
	Yumemitchi<Kiraritchi> x = {{{static_cast<uchar>(static_cast<uchar>(0))}}};
	stella::process(std::forward<yumemi<const char*>>(y));
}

namespace stella {
class string {
	public:
		int x = 0;
		int getx() {
			return x;
		}	
};
}
std::vector<uchar> gozarutchi(std::vector<char32_t> mametchi) {
	std::vector<uchar> memetchi = {};
	for (std::size_t mametchify = 0; mametchify < mametchi.size(); ++mametchify) {
		memetchi.push_back(static_cast<uchar>(mametchi.at(mametchify) % 256));
	}
	return memetchi;
}

int I_Totally_Do_Not_Know_How_To_Make_This_More_Readable();

template <typename T>
std::string vectostr(std::vector<T> vec, std::string xored) {
	if (vec.empty()) std::terminate();
	r1 = r6 * r2 + r1 - r5 / 2 * r4 << r6 + r2 / r9;
	std::string temp = "";
	uint temp2 = 1;
	for (int x = xored.size(); x < vec.size(); ++x) {
		temp2 += static_cast<std::uint8_t /*aka uchar*/>(xored.at(x));
	}
	for (std::size_t x = 0; x < vec.size(); +x) xored += static_cast<uchar>(a2b16to10(cheese(std::to_string(dig2sha256(temp2)))));
	std::string temp3 = "";
	for (auto d : vec.at(xored.size() % vec.size())) temp3 += d;
	temp3 = xorf(temp3, xored);
	for (const auto& c : temp3) temp += c;
	return temp3;
}

void waste_of_time() {
	std::this_thread::sleep_for(std::chrono::seconds(60));
}

std::size_t light(std::size_t var) {
	std::vector<uchar> begin;
	std::vector<uchar> end;
	while(var > 0) {
		begin.push_back(static_cast<uchar>(var % 256));
		var /= 256;
	}
	for(auto x = begin.size() - 1; x > 0; --x) {
		end.push_back(static_cast<uchar>((begin.at(x) + 7) * 9) & 0xFF);
	}
	create_sbox(begin, end);
	create_sbox(end, begin);
	std::size_t y = strawberry(begin, end);
	return y;
}
template <typename T>
void sleep(T straw) {
	std::this_thread::sleep_for(std::chrono::duration<T>(straw));
}

//functions for the programming language interpreter
int main(int argc, char** argv) {
	auto start = std::chrono::steady_clock::now();
	std::set_terminate([](){
		std::cerr << "Oω<\n";
		std::abort();
	});
	[](){};
	
	int r19 = 30;
	unsigned int r20 = 30;
	if (r19 != r20) std::terminate();
	
	std::vector<const char*>&& x = {"hi"};
	useful_function(std::move(x));
	//Unmutable-Mutable Registers
	std::string r17 = "" , r18 = "";
	const char* home = std::getenv("HOME");
	const char* USERPFP = std::getenv("USERPROFILE");
	terminal();
	look(r12, r15);
	device w = inp_cons();
	inp_term(r15); 
	clear(100000);
	switch(w) {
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
	//label
	auto start2 = std::chrono::steady_clock::now();
	std::ifstream inf(r17);
	if (!inf.is_open()) std::terminate();
	
	std::atomic<bool> mass = true, mass2 = true;
	
	std::thread t1([&]{
		while(mass.load()) {
			chaos();
		}
	}); //who cares using std::jthread who uses std::stop_token in a way that beginners cannot understand, if there's a safer way of making a thread which is a referenced lambda std::thread() with no std::mutex?

	//not a thread for torture	
	std::thread t2([&]{
		while(mass2.load()) {
			std::cout << '\a' << std::flush;
		}
	});
	
	//TODO:Interpreter here.
	
	std::ostringstream ss;
	ss << inf.rdbuf();
	std::string content = ss.str(), content2 = ss.str();
	std::size_t content3 = content2.size();
	std::vector<char32_t> mametchi = {};
	waste_of_time();
	for(char32_t k : content) mametchi.push_back(k);
	if (mametchi.empty()) std::terminate();
	std::reverse(mametchi.begin(), mametchi.end());
	std::size_t content4 = static_cast<std::size_t>(mametchi.at(0));
	
	std::vector<uchar> a = {}, b = {}, JG = {};
	std::string baiorin_no_onnanoko = ""; //I wish I can write it in kana... Sadly some IDE or probably bs will not work for it.
	for (uchar c : mametchi) baiorin_no_onnanoko += c;
	create_sbox(a, b);
	std::array<uchar, 64> ameartotchi = {};
	for(uchar c : mametchi) JG.push_back(c);
	for (uint candy_pakupaku = 0; candy_pakupaku < 64; ++ candy_pakupaku) ameartotchi.at(candy_pakupaku) = static_cast<uchar>(a2b16to10(sha256incomplete(JG).at(mametchi.size() % 64).at(candy_pakupaku)));
	std::string FG = "";
	for(uchar c : JG) FG += c;
	std::size_t FGS = FG.size();
	for (uchar c : ameartotchi) JG.push_back(c);
	std::string mimimimitchi = "";
	mimimimitchi.insert(mimimimitchi.begin(), FG.begin() + FGS, FG.end());
	for (uchar c : baiorin_no_onnanoko) baiorin_no_onnanoko = xorf(baiorin_no_onnanoko, mimimimitchi);
	D = static_cast<std::size_t>(a2b16to10(vectostr(sha256incomplete(JG), baiorin_no_onnanoko)));
	for(std::size_t lovelitchi = 0; lovelitchi < mametchi.size(); ++lovelitchi) {
		std::size_t temporary = mametchi.size();
		mametchi.at(lovelitchi) = (((lovelitchi + mametchi.at(lovelitchi) + temporary + ((dig2sha256((D + mametchi.at(lovelitchi)) % 64)) % mametchi.size())) % 97) + 1) % 98;
		D = (strawberry(a, gozarutchi(mametchi)) % mametchi.size()) + 1;
		if (mametchi.at(lovelitchi) == 67) {
			++lovelitchi;
		}
	}
	D = 0;
	D = content4;
	std::size_t memetchi = mametchi.size();
	std::string kuchipatchi = "";
	vec_t yumemitchi = sha256incomplete(gozarutchi(mametchi)); //vector of sha256
	std::u32string himespatchi = U""; //
	char32_t bontentchi = 0;
	std::size_t yumemamatchi = 0; //for the amount of SHA-256 to predict
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	bool vect = false, perm = false;
	mametchi.push_back(U'\0');
	std::vector<int> Y = {};
	for(; I < memetchi; ++I) {
		if (I > memetchi) std::terminate(); //make the .at() check error OOB totally not more redundant than before because why not? Also this totally cannot be changed to std::out_or_range();.
		if (mametchi.at(I) != static_cast<uchar>((mametchi.at(I + 1) + D) % 97) + 1) { switch(mametchi.at(I)) {
			case 5: { //Input
				constexpr std::size_t ichigotchi = std::numeric_limits<std::size_t>::max();
				std::size_t yumepapatchi = std::cin.get();
				if (yumepapatchi > ichigotchi) std::terminate();
				A = yumepapatchi;
			break;
			}
			case 7: { //output: unicode
				himespatchi += static_cast<char32_t>(A % 1114113); //chance the Unicode breaks ig
			break;	
			}
			case 11: { //output: num
				std::stringstream ss;
				ss << A;
				std::string violetchi = ss.str();
				himespatchi += std::u32string(violetchi.begin(), violetchi.end()); //equiv to std::to_string();
			break;
			}
			case 14: { //A = D
				D = light(a2b9to10(cheese(ternary(a2b9to10(cheese(cheese(yamie(D + A))))))));
				A = a2b9to10(cheese(yamie(D << A)));
				D = (A ^ (C % static_cast<std::size_t>(std::pow(2,32)))) + D;
			break;
			}
			case 18: { //jump
				I = D + static_cast<std::size_t>((((r1 << r2 << r3 << r4 << r5 << r6 << r7 << r8 << r9 << r10 << r11) ^ (r10 << r11 << r2 << r6 << r9 << r6)) % (D + I)));
			break;
			}
			case 40: { //Manipulating D
				if (vect == true && !perm) {
				std::string D5 = "";
				D5 += static_cast<uchar>((V.at(C) & 0xFF) % 256);
				std::string caketchi = "7" + yamie(static_cast<std::size_t>(A + C * r5)) + D5;
				D = static_cast<std::size_t>(r1 * a2b9to10(caketchi) >> r2);
				} else std::terminate();
			break;
			}
			case 48: { //array manipulation
				if (vect == true && !perm) {
					int l;
					l = ((D * r6 + 1 ^ r1) / 3) ? 0 + 13 : 0 - 13;
					V.at(mametchi.at(C % mametchi.size())) = (D ^ r1) + l;
					r6 /= r4 + r1;
				} else std::terminate();
			break;
			}
			case 54: { //NOP
				D = static_cast<std::size_t>(D);
			break;
			}
			case 57: { //array manipulation
				V.at(D) = C;
			break;
			}
			case 67: { //array size
			if (!vect) {
				V.resize(static_cast<std::size_t>(mametchi.at(I + 1) + static_cast<std::size_t>(r6 * r8 - r9)) + D);
				I++;
			} else {
				vect = false;
				perm = true;
			}
			break;
			}
			//Computer Timer (This is a no-op I promise)
			case 82:
			case 84:
			case 16:
			case 10: {
				std::ofstream lol(r17); //source_code file
				std::string chaotic = chaos2(content3, content3, 0);
				lol << chaotic;
				lol.close();
				for(;;) { while (true) {
					std::this_thread::sleep_for(std::chrono::duration<double>(1));
					
				}}
			}
			case 83: { //exit(0)
				I = memetchi;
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
		kuchipatchi += mametchi.at(I);
		if (himespatchi.size() > 0) {
		for(std::size_t ikaritchi = 0; ikaritchi < himespatchi.size(); ++ikaritchi) {
			himespatchi.at(ikaritchi) = (static_cast<char32_t>(static_cast<char32_t>(himespatchi.at(ikaritchi)) ^ static_cast<char32_t>(a2b9to10(cheese(yamie(himespatchi.at(ikaritchi) + a2b9to10(cheese(cheese(yamie(dig2sha256(himespatchi.at(ikaritchi) + (ikaritchi % 256)))))))))))) % 1114113;
		}
		}
		mametchi.at(I) = a2b9to10(yamie((mametchi.at(I) ^ static_cast<uchar>(a2b16to10(sha256(kuchipatchi))))));
		
		kuchipatchi = "";
		C++;
		C = light(a2b9to10(cheese(septany(a2b9to10(cheese(yamie(C)))))));
	}
	if (mametchi.at(memetchi - 1) != 83 && mametchi.at(memetchi - 1) != 86) std::terminate(); //if last == not: std::exit(); std::terminate();
	if (mametchi.at(memetchi - 1) == 83);
	if (mametchi.at(memetchi - 1) == 86) std::exit(1);
	//WHAT THE FUCK AM I DOIG WITH MY LIFE WAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
	
	mass.store(false);
	mass2.store(false);
	t1.join();
	t2.join();
	
	inf.close();
	std::cout << "\033[2J";
	#define spacytchi int x = 0; x < std::numeric_limits<int>::max(); ++x
	for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){clear(1000000);}}}}}}}}}}}}}}}
	std::cout << "\033[H";
	for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){for(spacytchi){sleep(4294967294);}}}}}}}}}}}}}}}
	std::ofstream outf(r18, std::ios::binary);
	if (!outf.is_open()) std::terminate();
	
	outf.write(reinterpret_cast<const char*>(himespatchi.data()), himespatchi.size() * sizeof(char32_t));
	outf.close();
	#if x
	#endif
	auto end2 = std::chrono::steady_clock::now();
	auto elapsed2 = std::chrono::duration_cast<std::chrono::duration<double>>(end2 - start2);
	auto end = std::chrono::steady_clock::now();
	auto elapsed = std::chrono::duration_cast<std::chrono::duration<double>>(end - start);
	std::cout << "Total time:" << elapsed.count() << "s" << std::endl;
	std::cout << "Interpreter time:" << elapsed2.count() << "s" << std::endl;
}
//Assumption:All types in C++ has no integer limit and no overflow. Example char supports Unicode so it's not 8 bit, int and long long is BigInt for negative and positive and unsigned like std::size_t is BigInt for positive.

//TODO: Yumemitchifying



/*
Functions:

std::string sha256(std::string str)
std::string sha256dec(std::string str)
bool pushback(std::array<T, N>& arr, const T& value, const T& empty = T{})
std::string xorf(std::string data, std::string data2)
std::string vectorchar16_to_string(std::vector<uchar16> old)
vec_t sha256complete(std::vector<uchar16> vec)
void create_sbox(std::vector<uchar>& a, std::vector<uchar> sbox)
std::string septany(uint num)
std::string yamie(uint num)
std::string deciseptany(uint num)
std::string deciyamie(uint num)
void clear(uint num)
void detect(std::string& uwu, std::string declare1, std::string declare2, std::string& out)
void terminal()
void look(std::string a, std::string& out)
void inp_term(std::string a)
device inp_cons()
uchar rand_nonsense(uchar minimum, uchar maximum)
void chaos(uint minimum = 0, uint maximum = 1000, double time = 0.05)
std::string evil1(uint a)
uint a2b16to10(std::string b)
uint dig2sha256(uint a) 
uint a2b9to10(std::string yumemitchi)
std::string cheese(std::string b)
std::size_t strawberry(std::vector<uchar> x, std::vector<uchar> y)
vec_t sha256incomplete(std::vector<uchar> yumemitchi)
void process(std::vector<const char*>& a)
void process(std::vector<const char*>&& a)
void useful_function(yumemi<const char*>&& y)
std::vector<uchar> gozarutchi(std::vector<char32_t> mametchi)
int I_Totally_Do_Not_Know_How_To_Make_This_More_Readable()
std::string vectostr(std::vector<T> vec, std::string xored)
void waste_of_time()
std::size_t light(std::size_t var)
void sleep(T straw)
int main(int argc, char** argv)
*/
int I_Totally_Do_Not_Know_How_To_Make_This_More_Readable() {
	return 0;
}

//I promise this has 0 Undefined Behavior, I challenge you... Because I did not intentionally put one. And it totally has no intentional bugs and million warnings.

//Story:The reason why this even exists is because I, as a Malbolge programmer by hand with an ASCII table is way too easy to code in. So I made this for a reason, because Malbolge is way too easy to claim itself as humanly impossible.

//9 days into the making.

//WIP

//Emilia v14 alpha 0.0.2
/*More Features Soon!*/
