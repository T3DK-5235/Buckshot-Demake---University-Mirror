#pragma once
#include <string>
#include <list>

namespace EventSystem
{
	static int listenerIDCounter = 0;

	//Allows event class to reference eventListener before it is declared properly
	class EventListener;

	class Event
	{
	private:
		std::list<EventListener*> listeners;
		std::string sentValue;
	public:
		// C++ version of abtract classes.
		Event();
		~Event();
		void Listen(EventListener* listener);
		void Remove(EventListener* listener);
		void Broadcast();
		void Raise(std::string);
	};

	class EventListener
	{
	private:
		std::string subjectSentValue;
		Event& event;
		int listenerID;
	public:
		EventListener(Event& event);
		~EventListener();
		void UpdateListener(const std::string &sentMessage);
		void RemoveListener();
		void PrintInfo();
	};
}
