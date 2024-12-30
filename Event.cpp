#include "EventHandler.h"

namespace EventSystem
{

	Event::Event()
	{
		listeners = {};
		sentValue = "";
	}

	Event::~Event() {}

	void Event::Listen(EventListener* listener)
	{
		listeners.push_back(listener);
	}

	void Event::Remove(EventListener* listener)
	{
		listeners.remove(listener);
	}

	void Event::Broadcast()
	{
		for (std::list<EventListener*>::iterator i = listeners.begin(); i != listeners.end(); ++i)
		{
			(*i)->UpdateListener(sentValue);
		}
	}

	void Event::Raise(std::string sentValue)
	{
		this->sentValue = sentValue;
		Broadcast();
	}

}