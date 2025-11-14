

#include "OpenCvImageSequenceGrabber.h"


// -------------------------------------------------------------------------------------
//
OpenCvImageSequenceGrabber::OpenCvImageSequenceGrabber( )
{

	isPlaying = false;
	isDonePlaying = false;

	outputImageWidth	= -1;
	outputImageHeight	= -1;

	currFrame = -1;
	frameAmount = -1;

	flipParam = 99;

	loopMode = VID_LOOP_MODE_ON;

	targetFormat = VID_FORMAT_BGR; // we will always get BGR from the image loader (I think)
}

// -------------------------------------------------------------------------------------
//
void OpenCvImageSequenceGrabber::init( string _srcPath, int _targetWidth, int _targetHeight )
{
	currFrame = 0;

	destinationImage = cvCreateImage (cvSize (_targetWidth, _targetHeight), IPL_DEPTH_8U, 3 );

	outputImageWidth  = _targetWidth;
	outputImageHeight = _targetHeight;


	ADirectoryListing* sourceDirectoryList = new ADirectoryListing( (char *)_srcPath.c_str() );
	cout << "There are " << sourceDirectoryList->fileList.size() << " files in that directory." << endl;

	sourceImageFileNames = sourceDirectoryList->returnFileListWithTheseExtensions("png tga jpg bmp tif tiff");
	cout << "Of those " << sourceImageFileNames.size() << " are valid." << endl;

	for( unsigned int i = 0; i < sourceImageFileNames.size(); i++ )
	{
		string tempStr = _srcPath + sourceImageFileNames.at(i);
		sourceImageFilePaths.push_back( tempStr );
	}

	// write the order into a text file to see if there are in order
	//ofstream myfile; myfile.open ("filenames.txt"); for( int i = 0; i < sourceImageFilePaths.size(); i++ ) { myfile << i << ":	" << sourceImageFilePaths.at(i) << endl; }

	frameAmount = sourceImageFilePaths.size();

	imageDataLength = outputImageWidth * outputImageHeight * 3;
	finalImageDataPointer = new unsigned char[imageDataLength];

	for( int i = 0; i < imageDataLength; i++ ) { finalImageDataPointer[i] = 0; }

	// give us something to look at in the first frame
	fillBufferWithFrame( 0 );
		
	grabbedFirstImage = true;

	isPlaying = true;

}

// -------------------------------------------------------------------------------------
//
OpenCvImageSequenceGrabber::~OpenCvImageSequenceGrabber()
{

}

// -------------------------------------------------------------------------------------
//
void OpenCvImageSequenceGrabber::update()
{
	if( !isPlaying ) return;

	fillBufferWithFrame( currFrame );

	currFrame++;
	if( currFrame >= frameAmount )
	{
		if( loopMode == VID_LOOP_MODE_ON )
		{
			currFrame = 0;
		}
		else if ( loopMode == VID_LOOP_MODE_OFF )
		{
			isDonePlaying = true;
			currFrame = frameAmount-1; // unless we are looping	
		}

	}
}

// -------------------------------------------------------------------------------------
//
bool OpenCvImageSequenceGrabber::haveNewFrame()
{
	
	return true;
}

// -------------------------------------------------------------------------------------
//
void OpenCvImageSequenceGrabber::doneWithCurrentFrame()
{

}

// -------------------------------------------------------------------------------------
//
void OpenCvImageSequenceGrabber::play()
{
	isPlaying = true;
}

// -------------------------------------------------------------------------------------
//
void OpenCvImageSequenceGrabber::pause()
{
	isPlaying = !isPlaying;
}

// -------------------------------------------------------------------------------------
//
void OpenCvImageSequenceGrabber::stop()
{
	isPlaying = false;
}

// -------------------------------------------------------------------------------------
//
void OpenCvImageSequenceGrabber::fillBufferWithFrame( int _num )
{

	cout << "Image: " << _num << "	" << sourceImageFilePaths.at( _num ) << endl;


	IplImage* imageFromDisk = cvLoadImage( sourceImageFilePaths.at( _num ).c_str() );
	if(!imageFromDisk) cout << "Could not load image file: " << sourceImageFilePaths.at( _num ) << endl;

	cvResize( imageFromDisk, destinationImage );
	
	if( flipParam < 4 ) cvFlip( destinationImage, NULL, flipParam );

	cvReleaseImage( &imageFromDisk );
	

	// copy data to buffer, we need to do this so that the row skip is right
	
	//finalImageDataPointer = new unsigned char[imageDataLength];
	
	// destinationImage->widthStep;

	int tmpCount = 0;

	unsigned char* src = (unsigned char*)destinationImage->imageData;
	unsigned char* dst = finalImageDataPointer;

	int rowDataWidth = outputImageWidth * 3;

	for( int i = 0; i < outputImageHeight; i++ )
	{
		memcpy( dst, src, rowDataWidth );
		src += destinationImage->widthStep;
		dst += rowDataWidth;
	}


}

// -------------------------------------------------------------------------------------
//
void OpenCvImageSequenceGrabber::setPosition(float pct)
{
	currFrame = (int)( pct * (float)(frameAmount-1) );
}	

// -------------------------------------------------------------------------------------
//
float OpenCvImageSequenceGrabber::getDuration()
{
	return 1.0f;
}

// -------------------------------------------------------------------------------------
//
float OpenCvImageSequenceGrabber::getPosition()
{
	return (float)currFrame / (float)(frameAmount-1);
}


/*
//string mouseMaskImageFileName = "SmallQuestionMark.png";
string mouseMaskImageFileName = "ModelFromSide.png";

mouseMaskImage = cvLoadImage( mouseMaskImageFileName.c_str() );
if(!mouseMaskImage) printf("Could not load image file: %s\n", mouseMaskImageFileName );
*/