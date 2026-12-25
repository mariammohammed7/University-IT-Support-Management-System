#include <iostream>
#include <fstream> 

using namespace std;

template <class T>
class Node {
public:
	T data;
	Node<T>* next;
	Node(const T& value, Node<T>* ptr = nullptr) {
		data = value;
		next = ptr;

	}
};
template <class T>
class Queue {
protected:
	Node<T>* front;
	Node<T>* rear;
	int count;
public:
	Queue() {
		front = nullptr;
		rear = nullptr;
		count = 0;
	}
	bool IsEmpty() const {
		return (front == nullptr);
	}
	void Enqueue(const T& data) {
		Node<T>* newNode = new Node<T>(data, nullptr);
		if (IsEmpty()) {
			front = rear = newNode;
		}
		else {
			rear->next = newNode;
			rear = newNode;

		}
		count++;

	}
	T Dequeue() {
		if (IsEmpty()) {
			cout << "Queue is empty";
			return T();
		}
		else {
			Node<T>* Curr = front;
			T x = Curr->data;
			front = front->next;
			if (IsEmpty()) {
				rear = nullptr;
			}
			delete Curr;
			count--;
			return x;
		}
	}
	T peek()const {
		if (IsEmpty()) {
			return T();
		}
		else {
			T x = front->data;
			return x;
		}
	}
	int Get_Count()const {
		return count;
	}

	void print()const {
		Node<T>* temp = front;
		while (temp != nullptr) {
			cout << temp->data << ",";
			temp = temp->next;
		}
	}
	virtual ~Queue() {
		while (!IsEmpty()) {
			Dequeue();
		}
	}
};




template <class T>
class PriorityQueue {
protected:
	Node<T>* front;
	Node<T>* rear;
	int count;
	bool (*higher)(T a, T b);

public:
	PriorityQueue(bool (*cmp)(T, T)) {
		front = nullptr;
		rear = nullptr;
		count = 0;
		higher = cmp;
	}
	bool IsEmpty() const {
		return front == nullptr;
	}
	void Enqueue(const T& d) {
		Node<T>* newNode = new Node<T>(d, nullptr);
		if (IsEmpty()) {
			rear = front = newNode;
		}
		else {
			rear->next = newNode;
			rear = newNode;
		}
		count++;
	}
	T Dequeue() {
		if (IsEmpty()) {
			cout << "the priority queue is empty";
			return T();
		}
		Node<T>* best = front;
		Node<T>* bestprevious = nullptr;
		Node<T>* previous = front;

		for (Node<T>* current = front->next; current != nullptr; previous = current, current = current->next) {
			if (higher(current->data, best->data)) {
				best = current;
				bestprevious = previous;
			}
		}
		T x = best->data;
		if (best == front) {
			front = front->next;
		}
		else {
			bestprevious->next = best->next;
		}
		if (best == rear) {
			rear = bestprevious;
		}
		delete best;
		count--;
		return x;
	}

	T Peek()const {
		if (IsEmpty()) {
			cout << "the priority queue is empty";
			return T();
		}
		Node<T>* best = front;
		for (Node<T>* current = front->next; current != nullptr; current = current->next) {
			if (higher(current->data, best->data)) {
				best = current;
			}
		}
		return best->data;
	}

	void print()const {
		PriorityQueue<T> temp(higher);
		for (Node<T>* current = front; current != nullptr; current = current->next) {
			temp.Enqueue(current->data);
		}
		while (!temp.IsEmpty()) {
			cout << temp.Dequeue() << ",";
		}
	}

	int Get_Count()const {
		return count;
	}

	virtual ~PriorityQueue() {
		while (!IsEmpty()) {
			Dequeue();
		}
	}



};

enum TicketStatus { Waiting = 0, Inservice, Completed, Cancelled };
enum TicketType { NR = 0, SR, UR };
class Ticket {

private:
	int RID;
	int QT;
	int LID;
	int PC;
	int PR;
	int AT;
	int SST;
	int FT;
	int TID;
	int Duration;
	char Category;
	TicketStatus Status;
	TicketType Type;

public:
	Ticket(int rid = 0, int qt = 0, int lid = 0, int pc = 0, int pr = 0, TicketType t = NR, char category = 'B', int duration = 0) {
		RID = rid;
		QT = qt;
		LID = lid;
		PC = pc;
		PR = pr;
		AT = -1;
		SST = -1;
		FT = -1;
		TID = -1;
		Duration = duration;
		Category = category;
		Status = Waiting;
		Type = t;

	}

	void setAT(int v) {
		AT = v;
	}
	void setSST(int v) {
		SST = v;
	}
	void setFT(int v) {
		FT = v;
	}
	void setTID(int v) {
		TID = v;
	}
	void setDuration(int v) {
		Duration = v;
	}
	void setCategory(char v) {
		Category = v;
	}
	void setTicketStatus(TicketStatus s) {
		Status = s;
	}

	int getRID()const {
		return RID;
	}
	int getQT()const {
		return QT;
	}
	int getLID()const {
		return LID;
	}
	int getPC()const {
		return PC;
	}
	int getPR()const {
		return PR;
	}
	int getAT()const {
		return AT;
	}
	int getSST()const {
		return SST;
	}
	int getFT()const {
		return FT;
	}
	int getDuration()const {
		return Duration;
	}
	int getTID()const {
		return TID;
	}
	TicketType getType()const {
		return Type;
	}
	char getCategory()const {
		return Category;

	}
	TicketStatus getStatus()const {
		return Status;
	}

};


enum TechnicianType { GT = 0, ST };
class Technician {
private:
	int ID;
	TechnicianType type;
	Ticket* current;
	int BusyTime;
public:
	Technician(int id = 0, TechnicianType t = GT) {
		BusyTime = 0;
		ID = id;
		current = nullptr;
		type = t;
	}
	int getID()const {
		return ID;
	}
	int getBusyTime()const {
		return BusyTime;
	}

	TechnicianType gettype()const {
		return type;
	}
	Ticket* getcurrent()const {
		return current;
	}
	void Assign(Ticket* t, int now) {
		t->setAT(now);
		t->setSST(now);
		t->setFT(now + t->getDuration());
		t->setTID(ID);
		t->setTicketStatus(Inservice);
		current = t;
	}
	Ticket* Complete() {
		if (!current) return nullptr;
		BusyTime += current->getDuration();
		current->setTicketStatus(Completed);
		Ticket* t = current;
		current = nullptr;
		return t;
	}
	Ticket* Cancel(int now) {
		if (!current)return nullptr;
		BusyTime += now - current->getSST();
		current->setTicketStatus(Cancelled);
		current->setFT(now);
		Ticket* t = current;
		current = nullptr;
		return t;
	}


};

ostream& operator<<(ostream& os, const Ticket* t) {
	if (t) {
		os << t->getRID();
	}
	return os;
}
ostream& operator<<(ostream& os, const Technician* t) {
	if (t) {
		os << "T" << t->getID();
	}
	return os;
}

bool urHigher(Ticket* a, Ticket* b) {
	if (a->getPR() != b->getPR()) {
		return a->getPR() > b->getPR();
	}
	if (a->getQT() != b->getQT()) {
		return a->getQT() < b->getQT();
	}
	return a->getRID() < b->getRID();
}


bool LowerTechnicianID(Technician* a, Technician* b) {
	return a->getID() < b->getID();
}

bool HigherBusyTechnician(Technician* a, Technician* b) {
	Ticket* Ta = a->getcurrent();
	Ticket* Tb = b->getcurrent();
	if (Ta == nullptr || Tb == nullptr) {
		return a->getID() < b->getID();
	}
	if (Ta->getFT() != Tb->getFT()) {
		return Ta->getFT() < Tb->getFT();
	}
	return Ta->getRID() < Tb->getRID();
}


template<class T>
class NRQueue : public Queue<T> {
public:
	T CancelById(int rid) {
		Node<T>* previous = nullptr;
		Node<T>* current = this->front;
		while (current) {
			if (current->data->getRID() == rid) {
				T cancelled = current->data;
				if (current == this->front) {
					this->front = current->next;
					if (this->front == nullptr) {
						this->rear = nullptr;
					}

				}
				else {
					previous->next = current->next;
					if (current == this->rear) {
						this->rear = previous;
					}
				}
				this->count--;
				delete current;
				return cancelled;
			}
			previous = current;
			current = current->next;
		}
		return T();
	}


	T GetTicketAT(int idx)const {
		if (idx < 0 || idx >= this->count) {
			return T();
		}
		Node<T>* temp = this->front;
		for (int i = 0; i < idx; i++) {
			temp = temp->next;
		}
		return temp->data;
	}
};

template<class T>
class BusyPriorityQueue : public PriorityQueue<T> {
public:
	BusyPriorityQueue(bool (*cmp)(T, T)) : PriorityQueue<T>(cmp) {};


	T RemoveByTicketID(int rid) {
		Node<T>* previous = nullptr;
		Node<T>* current = this->front;
		while (current) {
			Ticket* ticket = current->data->getcurrent();
			if (ticket != nullptr && ticket->getType() == NR && ticket->getRID() == rid) {
				T removed = current->data;
				if (current == this->front) {
					this->front = current->next;
					if (this->front == nullptr) {
						this->rear = nullptr;
					}
				}
				else {
					previous->next = current->next;
					if (current == this->rear) {
						this->rear = previous;
					}
				}
				this->count--;
				delete current;
				return removed;

			}
			previous = current;
			current = current->next;

		}
		return T();
	}

	void PrintTechnecianWithassignedTicket()const {
		PriorityQueue<T> temp(this->higher);
		for (Node<T>* current = this->front; current != nullptr; current = current->next) {
			temp.Enqueue(current->data);
		}
		while (!temp.IsEmpty()) {
			T technician = temp.Dequeue();
			cout << "T" << technician->getID() << "(R" << technician->getcurrent()->getRID() << "),";
		}
	}

};


template <class T>
class ProblemConfegurationQueue : public Queue<T> {
public:
	T GetProblemConfegurationByPC(int pc)const {
		if (pc<1 || pc > this->count) {
			return T();
		}
		Node<T>* temp = this->front;
		for (int i = 1; i < pc; i++) {
			temp = temp->next;
		}
		return temp->data;
	}

};


class ITUnit {
	NRQueue<Ticket*>             waitNR;
	Queue<Ticket*>               waitSR;
	PriorityQueue<Ticket*>       waitUR;
	PriorityQueue<Technician*>   freeST;
	PriorityQueue<Technician*>   freeGT;

public:
	ITUnit() : waitUR(urHigher), freeST(LowerTechnicianID), freeGT(LowerTechnicianID) {};

	~ITUnit() {

		Clear();
	}

	void Clear() {
		while (!waitNR.IsEmpty()) {
			waitNR.Dequeue();
		}
		while (!waitSR.IsEmpty()) {
			waitSR.Dequeue();
		}
		while (!waitUR.IsEmpty()) {
			waitUR.Dequeue();
		}
		while (!freeST.IsEmpty()) {
			freeST.Dequeue();
		}
		while (!freeGT.IsEmpty()) {
			freeGT.Dequeue();
		}

	}


	void AssignTickets(int now, BusyPriorityQueue<Technician*>& busy) {
		while (CountUR() > 0) {
			Technician* AssignedTechnician = nullptr;
			if (CountfreeGT() > 0) {
				AssignedTechnician = GetfreeGT();
			}
			else if (CountfreeST() > 0) {
				AssignedTechnician = GetfreeST();
			}
			else {
				break;
			}
			Ticket* AssignedTicket = GetURticket();
			AssignedTechnician->Assign(AssignedTicket, now);
			busy.Enqueue(AssignedTechnician);
		}

		while (CountfreeST() > 0 && CountSR() > 0) {
			Technician* AssignedTechnician = GetfreeST();
			Ticket* AssignedTicket = GetSRticket();
			AssignedTechnician->Assign(AssignedTicket, now);
			busy.Enqueue(AssignedTechnician);
		}

		while (CountNR() > 0 && CountfreeGT() > 0) {
			Technician* AssignedTechnician = GetfreeGT();
			Ticket* AssignedTicket = GetNRticket();
			AssignedTechnician->Assign(AssignedTicket, now);
			busy.Enqueue(AssignedTechnician);
		}
	}





	void InsertTicket(Ticket* tick) {
		if (tick->getType() == NR) {
			waitNR.Enqueue(tick);
		}
		else if (tick->getType() == SR) {
			waitSR.Enqueue(tick);
		}
		else {
			waitUR.Enqueue(tick);
		}
	}

	Ticket* GetURticket() {
		return waitUR.Dequeue();
	}
	Ticket* GetSRticket() {
		return waitSR.Dequeue();
	}
	Ticket* GetNRticket() {
		return waitNR.Dequeue();
	}
	Ticket* GetNRticketAt(int idx)const {
		return waitNR.GetTicketAT(idx);
	}
	Ticket* CancelNRticketByID(int idx) {
		return waitNR.CancelById(idx);
	}

	int CountNR()const {
		return waitNR.Get_Count();
	}
	int CountSR()const {
		return waitSR.Get_Count();
	}
	int CountUR()const {
		return waitUR.Get_Count();
	}
	bool NoWaiting()const {
		return (CountNR() == 0 && CountSR() == 0 && CountUR() == 0);
	}





	void InsertTechnician(Technician* tech) {
		if (tech->gettype() == ST) {
			freeST.Enqueue(tech);
		}
		else {
			freeGT.Enqueue(tech);
		}
	}
	Technician* GetfreeST() {
		return freeST.Dequeue();
	}
	Technician* GetfreeGT() {
		return freeGT.Dequeue();
	}
	int CountfreeST()const {
		return freeST.Get_Count();
	}
	int CountfreeGT()const {
		return freeGT.Get_Count();
	}



	const NRQueue<Ticket*>& getwaitNR()const {
		return waitNR;
	}
	const Queue<Ticket*>& getwaitSR()const {
		return waitSR;
	}
	const PriorityQueue<Ticket*>& getwaitUR()const {
		return waitUR;
	}
	const PriorityQueue<Technician*>& getfreeST()const {
		return freeST;
	}
	const PriorityQueue<Technician*>& getfreeGT()const {
		return freeGT;
	}
};

class UI {
	bool interactive;
public:
	UI() {
		interactive = true;
	}

	bool Isinteractive() const {
		return interactive;
	}

	void ReadMood() {
		int m = 0;
		cout << "Choose mode:" << "\n" << "1) Interactive " << "\n" << "2)Silent" << endl;
		if (!(cin >> m)) {
			cin.clear();
			m = 2;
		}
		cin.ignore(1000, '\n');

		interactive = (m == 1);
	}

	void ReadFileName(char* name) {
		cout << "Enter input file name:";
		cin.getline(name, 100);
	}
	void ReadOutputFileName(char* name) {
		cout << "Enter output file name:";
		cin.getline(name, 100);
	}
	void PrintMassage(const char* s)const {
		cout << s << endl;

	}
	void printStart()const {
		if (!interactive) {
			cout << "Silent mode" << endl;
		}
		cout << "Simulation Starts..." << endl;
	}
	void printEnd()const {
		cout << "Simulation Ends , Output file created" << endl;
	}
	void PrintStatus(int time, const ITUnit& unit, const BusyPriorityQueue<Technician*>& busy, const Queue<Ticket*>& finished, const Queue<Ticket*>& cancelled) const {
		cout << "Current Timestep: " << time << endl;

		cout << "Waiting UR" << endl;
		cout << unit.CountUR() << " UR: ";
		unit.getwaitUR().print();
		cout << endl;

		cout << "Waiting SR" << endl;
		cout << unit.CountSR() << " SR: ";
		unit.getwaitSR().print();
		cout << endl;

		cout << "Waiting NR" << endl;
		cout << unit.CountNR() << " NR: ";
		unit.getwaitNR().print();
		cout << endl;



		cout << "Available technicians" << endl;
		cout << unit.CountfreeST() << "ST," << unit.CountfreeGT() << " GT" << endl;


		cout << "Working technicians" << endl;
		cout << busy.Get_Count() << " working:";
		busy.PrintTechnecianWithassignedTicket();
		cout << endl;



		cout << "Finished" << endl;
		cout << finished.Get_Count() << " finished: ";
		finished.print();
		cout << endl;

		cout << "Cancelled" << endl;
		cout << cancelled.Get_Count() << " cancelled: ";
		cancelled.print();
		cout << endl;

	}

	void WaitEnter() const {
		if (!interactive) {
			return;
		}
		cout << "press enter to advance to the next minute. " << endl;
		cin.get();
	}



};



class ProblemConfiguration {
public:
	char Category;
	int duration;
};

class CancellationRecord {
public:
	int CT;
	int RID;
};

class Location {
	char (*LocationNames)[32];
	int* TotalCount;
	int* CompletedCount;
	int* CancelledCount;
	int count;
public:
	Location() {
		LocationNames = nullptr;
		TotalCount = nullptr;
		CompletedCount = nullptr;
		CancelledCount = nullptr;
		count = 0;
	}

	~Location() {
		delete[] LocationNames;
		delete[] TotalCount;
		delete[] CompletedCount;
		delete[] CancelledCount;
	}

	void Build(int locationcount) {
		delete[] LocationNames;
		delete[] TotalCount;
		delete[] CompletedCount;
		delete[] CancelledCount;
		count = locationcount;
		LocationNames = new char[locationcount][32];
		TotalCount = new int[locationcount];
		CompletedCount = new int[locationcount];
		CancelledCount = new int[locationcount];
		for (int i = 0; i < locationcount; i++) {
			TotalCount[i] = 0;
			CompletedCount[i] = 0;
			CancelledCount[i] = 0;
		}
	}

	void SetLocations(int locationID, const char* locationname) {
		int i = 0;
		while (locationname[i] != '\0' && i < 31) {
			LocationNames[locationID - 1][i] = locationname[i];
			i++;
		}
		LocationNames[locationID - 1][i] = '\0';

	}


	const char* GetLocationName(int locationID)const {
		if (locationID<1 || locationID > count) {
			return nullptr;
		}
		return LocationNames[locationID - 1];
	}

	int Get_LocationsCount() const {
		return count;
	}

	void SetAddRequest(int locationID) {
		if (locationID >= 1 && locationID <= count) {
			TotalCount[locationID - 1]++;
		}
	}
	void SetAddComplted(int locationID) {
		if (locationID >= 1 && locationID <= count) {
			CompletedCount[locationID - 1]++;
		}
	}
	void SetAddCancelled(int locationID) {
		if (locationID >= 1 && locationID <= count) {
			CancelledCount[locationID - 1]++;
		}
	}
	int GetTotal(int locationID)const {
		if (locationID < 1 || locationID > count) {
			return 0;
		}
		return TotalCount[locationID - 1];
	}

	int GetCompleted(int locationID)const {
		if (locationID < 1 || locationID > count) {
			return 0;
		}
		return CompletedCount[locationID - 1];
	}
	int GetCancelled(int locationID)const {
		if (locationID < 1 || locationID > count) {
			return 0;
		}
		return CancelledCount[locationID - 1];
	}




};

class Organizer {
	UI ui;
	ITUnit unit;
	Location locations;
	ProblemConfegurationQueue<ProblemConfiguration*> problemConfig;
	Queue<CancellationRecord*> allCancellations;
	BusyPriorityQueue<Technician*> busy;
	Queue<Ticket*> finished;
	Queue<Ticket*> cancelled;
	int numST;
	int numGT;
	Queue<Ticket*> allRequests;
	Queue<Ticket*> allTickets;
	Queue<Technician*> allTechnicians;

	int SumNR, SumSR, SumUR;
	int CompletedNR, CompletedSR, CompletedUR;
	int CancelCount;
	int SumWT;
	int SumRT;
	int FinalTime;







	bool LoadFile(const char* filename) {
		ifstream in(filename);
		if (!in.is_open()) {
			return false;
		}


		int L = 0;
		in >> L;
		locations.Build(L);
		char buf[64];
		for (int i = 0; i < L; i++) {
			in >> buf;
			locations.SetLocations(i + 1, buf);
		}

		int K = 0;
		in >> K;
		for (int i = 0; i < K; i++) {
			ProblemConfiguration* row = new ProblemConfiguration;
			char category[8];
			in >> category >> row->duration;
			row->Category = category[0];
			problemConfig.Enqueue(row);
		}


		in >> numST >> numGT;
		int id = 1;
		for (int i = 0; i < numST; i++) {
			Technician* technician = new Technician(id++, ST);
			allTechnicians.Enqueue(technician);
			unit.InsertTechnician(technician);
		}
		for (int i = 0; i < numGT; i++) {
			Technician* technician = new Technician(id++, GT);
			allTechnicians.Enqueue(technician);
			unit.InsertTechnician(technician);
		}


		int R = 0;
		in >> R;
		for (int i = 0; i < R; i++) {
			char requestType[8];
			int QT, RID, LID, PC, PR = 0;
			in >> requestType >> QT >> RID >> LID >> PC;
			TicketType type = UR;
			if (requestType[0] == 'N') {
				type = NR;
				SumNR++;
			}
			else if (requestType[0] == 'S') {
				type = SR;
				SumSR++;
			}
			else {
				in >> PR;
				SumUR++;
			}
			ProblemConfiguration* row = problemConfig.GetProblemConfegurationByPC(PC);
			int duration = 1;
			char category = 'B';
			if (row != nullptr) {
				duration = row->duration;
				category = row->Category;
			}
			Ticket* ticket = new Ticket(RID, QT, LID, PC, PR, type, category, duration);
			allTickets.Enqueue(ticket);
			allRequests.Enqueue(ticket);
			locations.SetAddRequest(LID);

		}
		int C = 0;
		in >> C;
		for (int i = 0; i < C; i++) {
			CancellationRecord* rec = new CancellationRecord;
			in >> rec->CT >> rec->RID;
			allCancellations.Enqueue(rec);
		}
		return true;


	}


	void CompleteServices(int now) {
		while (!busy.IsEmpty()) {
			Technician* technician = busy.Peek();
			Ticket* ticket = technician->getcurrent();
			if (ticket->getFT() > now) {
				break;
			}
			busy.Dequeue();
			ticket = technician->Complete();
			finished.Enqueue(ticket);

			SumWT += ticket->getSST() - ticket->getQT();
			SumRT += ticket->getFT() - ticket->getQT();
			if (ticket->getType() == NR) {
				CompletedNR++;
			}
			else if (ticket->getType() == SR) {
				CompletedSR++;
			}
			else {
				CompletedUR++;
			}
			locations.SetAddComplted(ticket->getLID());
			unit.InsertTechnician(technician);
		}

	}
	void ReleaseArrivals(int now) {
		while (!allRequests.IsEmpty() && allRequests.peek()->getQT() <= now) {
			unit.InsertTicket(allRequests.Dequeue());
		}
	}

	void ProcessCancellations(int now) {
		while (!allCancellations.IsEmpty() && allCancellations.peek()->CT <= now) {
			CancellationRecord* record = allCancellations.Dequeue();

			Ticket* ticket = unit.CancelNRticketByID(record->RID);
			if (ticket != nullptr) {
				ticket->setTicketStatus(Cancelled);
				cancelled.Enqueue(ticket);
				CancelCount++;
				locations.SetAddCancelled(ticket->getLID());
			}
			else {
				Technician* technician = busy.RemoveByTicketID(record->RID);
				if (technician != nullptr) {
					ticket = technician->Cancel(now);
					cancelled.Enqueue(ticket);
					CancelCount++;
					locations.SetAddCancelled(ticket->getLID());
					unit.InsertTechnician(technician);
				}
			}
			delete record;
		}
	}

	bool SimulationDone()const {
		return(allRequests.IsEmpty() && allCancellations.IsEmpty() && busy.IsEmpty());
	}

	bool WriteOut(const char* filename) {
		ofstream out(filename);
		if (!out.is_open()) {
			return false;
		}
		out << "FT RID QT WT ST AT TID LID" << endl;
		while (!finished.IsEmpty()) {
			Ticket* t = finished.Dequeue();
			out << t->getFT() << "      " << t->getRID() << "      " << t->getQT() << "    " << t->getSST() - t->getQT() << "    " << t->getSST()<< "    " << t->getAT() << "    " << t->getTID() << "     " << t->getLID() << endl;
		}

		int totalrequests = SumNR + SumSR + SumUR;
		int totalComplete = CompletedNR + CompletedSR + CompletedUR;
		int numbertechnician = numST + numGT;


		int totalBusy = 0;
		for (int i = 0; i < numbertechnician; i++) {
			Technician* technician = allTechnicians.Dequeue();
			totalBusy += technician->getBusyTime();
			allTechnicians.Enqueue(technician);
		}
		double avgWait = 0, avgResolution = 0, avgBusy = 0, utilisation = 0;
		if (totalComplete > 0) {
			avgWait = (double)SumWT / totalComplete;
			avgResolution = (double)SumRT / totalComplete;
		}
		if (numbertechnician > 0) {
			avgBusy = (double)totalBusy / numbertechnician;
			utilisation = 100.0 * totalBusy / ((double)numbertechnician * FinalTime);
		}


		out.setf(ios::fixed);
		out.precision(2);
		out << "Requests: " << totalrequests << "[NR: " << SumNR << ", SR: " << SumSR << ", UR: " << SumUR << "]" << endl;
		out << "Complted: " << totalComplete << "[NR: " << CompletedNR << ", SR: " << CompletedSR << ", UR: " << CompletedUR << "]" << endl;
		out << "Cancelled: " << CancelCount << endl;
		out << "Location: " << locations.Get_LocationsCount() << endl;
		out << "Technician: " << numbertechnician << "[Specialist: " << numST << ", General: " << numGT << "]" << endl;
		out << "Average waiting time: " << avgWait << endl;
		out << "Average resolution time: " << avgResolution << endl;
		out << "Average busy time: " << avgBusy << endl;
		out << "Simulation time: " << FinalTime << endl;
		out << "average utilisation: " << utilisation << "%" << endl;

		out << "Individual busy times: ";
		for (int i = 0; i < numbertechnician; i++) {
			Technician* technician = allTechnicians.Dequeue();
			out << "technician " << technician->getID() << " = " << technician->getBusyTime()<<";";
			allTechnicians.Enqueue(technician);
		}
		out << "Total = " << totalBusy << " minutes." << endl;
		out << "Tickets by locations: " << endl;
		for (int i = 1; i <= locations.Get_LocationsCount(); i++) {
			out << locations.GetLocationName(i) << ":" << locations.GetTotal(i) << "[Complete: " << locations.GetCompleted(i) << ", Cancelled: " << locations.GetCancelled(i) << "]" << endl;
		}
		return true;
	}


public:
	Organizer() : busy(HigherBusyTechnician) {
		numST = 0;
		numGT = 0;
		SumNR = SumSR = SumUR = 0;
		CompletedNR = CompletedSR = CompletedUR = 0;
		CancelCount = 0;
		SumWT = 0;
		SumRT = 0;
		FinalTime = 0;

	}

	~Organizer() {
		unit.Clear();
		while (!finished.IsEmpty()) {
			finished.Dequeue();
		}
		while (!cancelled.IsEmpty()) {
			cancelled.Dequeue();
		}
		while (!problemConfig.IsEmpty()) {
			delete problemConfig.Dequeue();
		}
		while (!allCancellations.IsEmpty()) {
			delete allCancellations.Dequeue();
		}
		while (!busy.IsEmpty()) {
			busy.Dequeue();
		}
		while (!allRequests.IsEmpty()) {
			allRequests.Dequeue();
		}
		while (!allTickets.IsEmpty()) {
			delete allTickets.Dequeue();
		}
		while (!allTechnicians.IsEmpty()) {
			delete allTechnicians.Dequeue();
		}

	}

	void RunPhase2() {
		ui.ReadMood();
		char fname[100];
		char outname[100];
		ui.ReadFileName(fname);
		ui.ReadOutputFileName(outname);

		if (!LoadFile(fname)) {
			ui.PrintMassage("Error: cannot open the input file.");
			return;

		}

		ui.printStart();

		int t = 1;
		while (true) {
			CompleteServices(t);
			ReleaseArrivals(t);
			ProcessCancellations(t);
			unit.AssignTickets(t, busy);

			if (ui.Isinteractive()) {
				ui.PrintStatus(t, unit, busy, finished, cancelled);
				ui.WaitEnter();
			}

			if (SimulationDone()) {
				break;
			}
			t++;
		}
		FinalTime = t;
		if (!unit.NoWaiting()) {
			ui.PrintMassage("Warning: some tickets can never be served (no eligible technician exists).");
		}
		if (!WriteOut(outname)) {
			ui.PrintMassage("Error: cannot create the output file.");
			return;
		}
		ui.printEnd();
	}


};

int main() {

	Organizer org;
	org.RunPhase2();
	return 0;

}