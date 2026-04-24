#include "Engine/Core/FileUtils.hpp"
#include <stdio.h>
#include "ErrorWarningAssert.hpp"
int FileReadToBuffer(std::vector<uint8_t>& outBuffer, const std::string& filename) {
	//read the file
	FILE* file;
	fopen_s(&file, filename.c_str(),"rb");
	if (!file) {
		ERROR_AND_DIE("File not found");
	}

	//find the size
	fseek(file, 0, SEEK_END);
	int size = ftell(file);
	outBuffer.resize(size);
	fseek(file, 0, SEEK_SET);
	fread(outBuffer.data(),1,size,file);
	/*int c;
	while ((c = fgetc(file)) != EOF) {
		outBuffer.push_back(c);
	}*/
	
	fclose(file);
	return size;
}
int FileReadToString(std::string& outString, const std::string& filename) {
	std::vector<uint8_t> outBuffer;
	int result=FileReadToBuffer(outBuffer, filename);
	std::string str(outBuffer.begin(), outBuffer.end());
	outString = str;
	return result;
}