
#include "AVideoGrabber.h"

//-------------------------------------------------------------------------------------------------------------------------------
//
AVideoGrabber::AVideoGrabber()
{

}

//-------------------------------------------------------------------------------------------------------------------------------
//
AVideoGrabber::~AVideoGrabber()
{
	#ifdef A_VIDEO_CAPTURE_POINTGREY
		videoGrabber.releaseResources();
	#endif
}

//-------------------------------------------------------------------------------------------------------------------------------
//
int AVideoGrabber::init( int _width, int _height, int _format, int _targetFormat, int _frameRate )
{

	#ifdef A_VIDEO_CAPTURE_POINTGREY

		int initResult = videoGrabber.init( _width, _height, _format, _targetFormat, _frameRate );
		return initResult;

	#elif A_VIDEO_CAPTURE_LIB_DC1394

		videoGrabber.init( _width, _height, _format, _targetFormat, _frameRate );
		return 1;

	#elif A_VIDEO_CAPTURE_DIRECTSHOW
		
		// this whole path is still a bit hackeroo
		videoGrabber.init( _width, _height );
		videoGrabber.targetFormat = _targetFormat;

		return 1;

	#elif A_VIDEO_CAPTURE_QUICKTIME_CAMERA

		videoGrabber.init( _width, _height );

	#else
		
			cout << "*************************************************************************************************************************************" << endl;
			cout << "There is no init( int _width, int _height, int _format, int _targetFormat, int _frameRate ) for the grabber type you have chosen"<< endl;
			cout << "*************************************************************************************************************************************" << endl;

		return 0;

	#endif
}

//-------------------------------------------------------------------------------------------------------------------------------
//
int AVideoGrabber::init( string _src, int _targetWidth, int _targetHeight )
{

	#ifdef A_VIDEO_CAPTURE_QUICKTIME_MOVIE

		videoGrabber.init( _src );

		return 1;

	#elif A_VIDEO_CAPTURE_OPENCV_IMAGE_SEQUENCE

		videoGrabber.init( _src, _targetWidth, _targetHeight );

		return 1;

	#else

		cout << "********************************************************************" << endl;
		cout << "There is no init( string _src ) for the grabber type you have chosen" << endl;
		cout << "********************************************************************" << endl;

		return 0;

	#endif

}


//-------------------------------------------------------------------------------------------------------------------------------
//
bool AVideoGrabber::haveNewFrame()
{
	return videoGrabber.haveNewFrame();
}

//-------------------------------------------------------------------------------------------------------------------------------
//
void AVideoGrabber::doneWithCurrentFrame()
{
	videoGrabber.doneWithCurrentFrame();
}


//-------------------------------------------------------------------------------------------------------------------------------
//
void AVideoGrabber::update()
{
	#ifdef A_VIDEO_CAPTURE_QUICKTIME_MOVIE
		videoGrabber.updateMovie();
	#elif A_VIDEO_CAPTURE_QUICKTIME_CAMERA
		videoGrabber.update();
	#elif A_VIDEO_CAPTURE_OPENCV_IMAGE_SEQUENCE
		videoGrabber.update();
	#endif
}

//-------------------------------------------------------------------------------------------------------------------------------
//
void AVideoGrabber::setFeaturesOnePushMode()
{
	#ifdef A_VIDEO_CAPTURE_LIB_DC1394

		videoGrabber.setFeaturesOnePushMode();

	#elif A_VIDEO_CAPTURE_POINTGREY

		videoGrabber.setFeaturesOnePushMode();

	#endif
}

//-------------------------------------------------------------------------------------------------------------------------------
//
bool AVideoGrabber::UICapable()
{
	#ifdef A_VIDEO_CAPTURE_POINTGREY
		return true;
	#elif A_VIDEO_CAPTURE_DIRECTSHOW
		return false;
	#elif A_VIDEO_CAPTURE_QUICKTIME_MOVIE
		return false;
	#elif A_VIDEO_CAPTURE_QUICKTIME_CAMERA
		return false;
	#elif A_VIDEO_CAPTURE_LIB_DC1394
		return true;
	#elif A_VIDEO_CAPTURE_OPENCV_IMAGE_SEQUENCE
		return false;
	#else
		return false;
	#endif
}

//-------------------------------------------------------------------------------------------------------------------------------
//
void AVideoGrabber::updateAllFeatureVals()
{
	#ifdef A_VIDEO_CAPTURE_LIB_DC1394

		videoGrabber.updateAllFeatureVals();

	#elif A_VIDEO_CAPTURE_POINTGREY

		videoGrabber.updateAllFeatureVals();

	#endif
}

//-------------------------------------------------------------------------------------------------------------------------------
//
void AVideoGrabber::setFeatureMode( int _val, int _feature )
{
	#ifdef A_VIDEO_CAPTURE_LIB_DC1394

		videoGrabber.setFeatureMode( _val, _feature );

	#elif A_VIDEO_CAPTURE_POINTGREY

		videoGrabber.setFeatureMode( _val, _feature );

	#endif
}


//-------------------------------------------------------------------------------------------------------------------------------
//
void AVideoGrabber::setFeatureStateOnOff( bool _val, int _feature, int _featureMode )
{
	#ifdef A_VIDEO_CAPTURE_LIB_DC1394

		videoGrabber.setFeatureStateOnOff( _val, _feature, _featureMode);

	#elif A_VIDEO_CAPTURE_POINTGREY

		videoGrabber.setFeatureStateOnOff( _val, _feature, _featureMode);

	#endif
}

//-------------------------------------------------------------------------------------------------------------------------------
//
void AVideoGrabber::setFeatureAbsoluteVal( float _val, int _feature )
{
	#ifdef A_VIDEO_CAPTURE_LIB_DC1394

		videoGrabber.setFeatureAbsoluteVal( _val, _feature);

	#elif A_VIDEO_CAPTURE_POINTGREY

		videoGrabber.setFeatureAbsoluteVal( _val, _feature);

	#endif
}

//-------------------------------------------------------------------------------------------------------------------------------
//
void AVideoGrabber::setFeatureVal( float _val, int _feature )
{
	#ifdef A_VIDEO_CAPTURE_LIB_DC1394

		videoGrabber.setFeatureVal( _val, _feature );
		
	#elif A_VIDEO_CAPTURE_POINTGREY

		videoGrabber.setFeatureVal( _val, _feature );

	#endif
}


//-------------------------------------------------------------------------------------------------------------------------------
//
void AVideoGrabber::setLoopType( int _loopType )
{
	#ifdef A_VIDEO_CAPTURE_QUICKTIME_MOVIE

		videoGrabber.setLoopType( _loopType );

	#endif
}

//-------------------------------------------------------------------------------------------------------------------------------
//
float AVideoGrabber::getPosition()
{
	#ifdef A_VIDEO_CAPTURE_QUICKTIME_MOVIE

		return videoGrabber.getPosition();

	#elif A_VIDEO_CAPTURE_OPENCV_IMAGE_SEQUENCE

		return videoGrabber.getPosition();

	#else

		return 0.0f;

	#endif
}

//-------------------------------------------------------------------------------------------------------------------------------
//
float AVideoGrabber::getSpeed()
{
	#ifdef A_VIDEO_CAPTURE_QUICKTIME_MOVIE

		return videoGrabber.getSpeed();

	#else
		return 0.0f;
	#endif
}


//-------------------------------------------------------------------------------------------------------------------------------
//
float AVideoGrabber::getDuration()
{
	#ifdef A_VIDEO_CAPTURE_QUICKTIME_MOVIE

		return videoGrabber.getDuration();

	#elif A_VIDEO_CAPTURE_OPENCV_IMAGE_SEQUENCE

		return videoGrabber.getDuration();

	#else
		return 0.0f;
	#endif
}

//-------------------------------------------------------------------------------------------------------------------------------
//
void AVideoGrabber::setPosition(float pct)
{
	#ifdef A_VIDEO_CAPTURE_QUICKTIME_MOVIE

		return videoGrabber.setPosition( pct );

	#elif A_VIDEO_CAPTURE_OPENCV_IMAGE_SEQUENCE

		return videoGrabber.setPosition( pct );

	#endif
}

//-------------------------------------------------------------------------------------------------------------------------------
//
void AVideoGrabber::setVolume(int volume)
{
	#ifdef A_VIDEO_CAPTURE_QUICKTIME_MOVIE

		return videoGrabber.setVolume( volume );

	#endif
}

//-------------------------------------------------------------------------------------------------------------------------------
//
void AVideoGrabber::setSpeed(float speed)
{
	#ifdef A_VIDEO_CAPTURE_QUICKTIME_MOVIE

		return videoGrabber.setSpeed( speed );

	#endif
}
