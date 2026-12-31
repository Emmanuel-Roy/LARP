make:
	clang++ -std=c++26 "-fmodule-file=std=build/std.pcm" src/main.cpp src/LARP_GGUF.cpp -o build/larp.exe