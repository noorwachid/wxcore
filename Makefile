build/wxcore.so:
	g++ -shared -fPIC -Isource -o build/wxcore.so source/wx/core/*.cpp

build/test_basic: build/wxcore.so
	g++ -Isource -o build/test_basic test/basic.cpp build/wxcore.so

build/test_hashtable: build/wxcore.so
	g++ -Isource -o build/test_hashtable test/hashtable.cpp build/wxcore.so

