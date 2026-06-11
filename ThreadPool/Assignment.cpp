//#include <windows.h>
//#include "WorkingThread.h"
#include "Assignment.h"
//#include "ext/string_.h"
#include <exception>


Assignment::~Assignment() noexcept
{
}


void Assignment::init(){
	if(m_Event.isOpen())
		m_Event.reset();
	else
		m_Event.create(0,0,nullptr);
}

void Assignment::uninit(){
	m_Event.close();
}

void Assignment::process() noexcept {
	try {
		m_IsComplete.store(false);
		m_Error.store(false);
		m_ErrorMessage.clear();
		try {
			function();
		}
		catch (const std::exception & e) {
			m_Error.store(true);
			m_ErrorMessage.assign_utf8(e.what());
		}
		catch (...) {
			m_Error.store(true);
			//m_ErrorMessage = _T("Unknown exception");
		}
		m_IsComplete.store(true);
	}
	catch (...) {}
}

int Assignment::wait(){
	return m_Event.wait();
}

int Assignment::wait(unsigned long ms){
	return m_Event.wait(ms);
}

