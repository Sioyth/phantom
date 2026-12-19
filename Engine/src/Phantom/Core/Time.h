#pragma once

namespace Phantom
{
	class Time
	{
		public:
			static void Update(double deltaTime) { _deltaTime = deltaTime; _elapsed += deltaTime; }
			static double DeltaTime() { return _deltaTime; }
			static double Elapsed() { return _elapsed; }

			// Stable address for systems that bind to the value (e.g. the shader graph).
			static double* DeltaTimePtr() { return &_deltaTime; }

		private:
			static inline double _deltaTime = 0.0;
			static inline double _elapsed = 0.0;
	};
}
