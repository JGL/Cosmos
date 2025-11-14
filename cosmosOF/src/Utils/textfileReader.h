


#ifndef _A_TEXTFILE_READER_H
#define _A_TEXTFILE_READER_H

#include <vector>
#include <string>
#include <iostream>
#include <fstream>

typedef std::vector<std::string> stringVect;

using namespace std;


class textfileReader
{

	public:

		textfileReader( char* fileName );
		~textfileReader();
		
		void Tokenize(const string& str, vector<string>& tokens, const string& delimiters = " " );
		string getLineXTokenY( int _line, int _token, const string& delim );
		vector<string> getLineXTokens( int _line, const string& delim );

		stringVect textLines;

	private:

};

#endif
