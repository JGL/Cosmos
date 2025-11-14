#ifndef FRAMECNT_H 
#define FRAMECNT_H 


#define FRAMERATE_COUNTERLIMIT  20               
// the fps value is updated each 
// FRAMERATE_COUNTERLIMIT frames 
// the fps precision depend on the 
// value set here 


class FrameRateCounter 
{ 
	public: 
		long frames; 
		long lasttime; 
		double fps; 


	public: 
		FrameRateCounter() 
		{ 
			//      Constructor 
			Reset(); 
		} 


		~FrameRateCounter() 
		{ 
			//      Destructor 
		} 


		void Reset() 
		{ 
			//      Reset all values 
			frames=0; 
			lasttime=0; 
			fps=0; 
		} 


		void BeginFrame( long current_time_in_millisec ) 
		{ 
			//      To call before the screen is updated 
		} 


		void EndFrame( long current_time_in_millisec ) 
		{ 
			//      To call after the screen is updated 


			frames++;               // increment the frame count 
			if (frames >= FRAMERATE_COUNTERLIMIT) { 
				//      update fps every "FRAMERATE_COUNTERLIMIT" frames 
				float dt; 


				//  calculate fps value 
				dt = (double)(current_time_in_millisec-lasttime)/1000.0; 
				if (dt>0) { 
					fps = (double)frames/dt; 
				} 


				//      reset frame and time values 
				frames = 0; 
				lasttime = current_time_in_millisec; 
			} 
		} 



}; 


#endif          // FRAMECNT_H 
