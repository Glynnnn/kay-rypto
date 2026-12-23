
UINT256_SRC = $(wildcard src/uint256/*.c)
UINT256_OBJ = $(patsubst src/uint256/%.c, build/uint256/%.o, $(UINT256_SRC))
UINT256_SO = ./lib/libuint256.so

CRYPTO_SRC = $(wildcard src/crypto/*.c)
CRYPTO_OBJ = $(patsubst src/crypto/%.c, build/crypto/%.o, $(CRYPTO_SRC))
CRYPTO_SO = ./lib/libkayrypto.so

BUILD = ./build
BUILD_CRYPTO = ./build/crypto
BUILD_UINT256 = ./build/uint256

default: $(UINT256_SO) $(CRYPTO_SO)



$(BUILD): 
	mkdir -p $@

$(BUILD_CRYPTO): $(BUILD)
	mkdir -p $@

$(BUILD_UINT256): $(BUILD)
	mkdir -p $@



$(UINT256_SO): $(UINT256_OBJ)
	gcc -o $@ $^ -shared 

build/uint256/%.o: src/uint256/%.c $(BUILD_UINT256)
	gcc -fPIC -Iinclude/uint256 -c $< -o $@



$(CRYPTO_SO): $(CRYPTO_OBJ)
	gcc -o $@ $^ -shared -luint256 -L$$(pwd)/lib

build/crypto/%.o: src/crypto/%.c $(BUILD_CRYPTO)
	gcc -fPIC -Iinclude/crypto -Iinclude/uint256 -c $< -o $@



main: $(UINT256_SO) main.c
	gcc -o main main.c -Iinclude/uint256 -Iinclude/crypto -luint256 -lkayrypto -L$$(pwd)/lib

main_run:
	@LD_LIBRARY_PATH=$$LD_LIBRARY_PATH:$$(pwd)/lib ./main

clean:
	rm -rf ./lib/*.so
	rm -rf ./build/crypto/*.o
	rm -rf ./build/uint256/*.o