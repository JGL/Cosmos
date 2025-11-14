
#include "textfileReader.h"
	

textfileReader::textfileReader( char* fileName )
{
	//stringVect textLines;

	int i,k;
	int amount;

	char* tempLine = new char[256];

	////////////////////////
	std::ifstream myFile (fileName);
	if (!myFile.is_open()) 
	{ 
		std::cout << "\n****** Error opening file: "; 
		std::cout << fileName;  
		std::cout << " ******* \n"; 
		//exit (1); 
	}
	else
	{
		while (!myFile.eof() )
		{
			myFile.getline( tempLine, 256 );
			if ( strcmp (tempLine, "") ) 
			{
				textLines.push_back( tempLine );
			}
		}
	}
	////////////////////////
}

textfileReader::~textfileReader()
{

}

string textfileReader::getLineXTokenY( int _line, int _token, const string& delim )
{
	vector<string> tmpStr;
	Tokenize( textLines[_line], tmpStr, delim );
	return tmpStr[ _token ];
}

vector<string> textfileReader::getLineXTokens( int _line, const string& delim )
{
	vector<string> tmpStr;
	Tokenize( textLines[_line], tmpStr, delim );
	return tmpStr;
}

void textfileReader::Tokenize(const string& str,
								vector<string>& tokens,
								const string& delimiters )
{
    // Skip delimiters at beginning.
    string::size_type lastPos = str.find_first_not_of(delimiters, 0);
    // Find first "non-delimiter".
    string::size_type pos     = str.find_first_of(delimiters, lastPos);

    while (string::npos != pos || string::npos != lastPos)
    {
        // Found a token, add it to the vector.
        tokens.push_back(str.substr(lastPos, pos - lastPos));
        // Skip delimiters.  Note the "not_of"
        lastPos = str.find_first_not_of(delimiters, pos);
        // Find next "non-delimiter"
        pos = str.find_first_of(delimiters, lastPos);
    }
}

