#ifndef ASSIGNMENT_H
#define ASSIGNMENT_H
class WorkingThread;

#include <event.h>
#include <atomic>
#include "ext/string_.h"

class Assignment {
	friend class WorkingThread;
	typedef sss::low::event Event;
	
	
private:
	std::atomic<bool> m_IsComplete;
	std::atomic<bool> m_Error;
	string_ m_ErrorMessage;
	Assignment::Event m_Event;	
	
public:
	inline Assignment() noexcept : m_IsComplete(false), m_Error(false) {}
	virtual ~Assignment() noexcept;	
	inline bool isComplete() const noexcept {
		return m_IsComplete;
	}
	inline const string_& getErrorMessage() {
		if (m_Error && m_ErrorMessage.empty())
			m_ErrorMessage = _T("Error");
		else if (!m_Error)
			m_ErrorMessage.clear();
		return m_ErrorMessage;
	}
	void init();	
	void uninit();	
	void process() noexcept;	
	int wait();	
	int wait(unsigned long ms);	
	virtual void function() = 0;	
	
};

#endif /* ASSIGNMENT_H */

