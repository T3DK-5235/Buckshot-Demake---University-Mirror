#include "EventHandler.h"
#include <iostream>

namespace EventSystem
{
	EventListener::~EventListener() {};

	EventListener::EventListener(Event& event) : event(event)
	{
		this->event.Listen(this);
		this->listenerID = listenerIDCounter++;
	}

	void EventListener::UpdateListener(const std::string& sentMessage)
	{
		this->subjectSentValue = sentMessage;
		//Store recieved messages (such as inputs) in a buffer, the game can then read this buffer, check for valid game inputs, and proceed.
		PrintInfo();
	}

	void EventListener::RemoveListener()
	{
		event.Remove(this);
	}

	void EventListener::PrintInfo()
	{
		std::cout << "Observer \"" << this->listenerID << "\": " << this->subjectSentValue << "\n";
	}
}