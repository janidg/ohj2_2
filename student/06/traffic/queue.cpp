#include "queue.hh"

// Implement the member functions of Queue here

Queue::Queue(unsigned int cycle):
    cycle_(cycle)
{

}

Queue::~Queue()
{

}

void Queue::enqueue(const string &reg)
{
    bool is_empty_ = first_ == nullptr;

    if (is_green_ && is_empty_){
        cout << "GREEN: The vehicle " << reg << " need not stop to wait" << endl;
        return;
    }

    Vehicle* new_vehicle = new Vehicle;
    new_vehicle->reg_num = reg;
    new_vehicle->next = nullptr;

    if (is_empty_){

        last_ = new_vehicle;
        first_ = new_vehicle;
        return;
    }

    last_->next = new_vehicle;
    last_ = new_vehicle;

    return;

}

void Queue::switch_light()
{


    if (is_green_){
        is_green_ = false;
    } else {
        is_green_ = true;
    }

    print();

    if (is_green_){
        if (first_ == nullptr){
            return;
        }
        unsigned int counter = 0;

        while (counter < cycle_ && first_ != nullptr){
            dequeue_();

            counter++;

        }

        if (not (counter < cycle_) || first_ == nullptr){
            is_green_ = false;
        }

        if ( first_ == nullptr ){
            last_ = nullptr;
            first_ = nullptr;
        }
    }


}

void Queue::reset_cycle(unsigned int cycle)
{
    cycle_ = cycle;
}

void Queue::print() const
{
    bool is_empty_ = first_ == nullptr;
    if (is_green_){
        cout << "GREEN: ";

        if (is_empty_){
            cout << "No vehicles waiting in traffic lights"<< endl;
            return;
        }

        Vehicle* current_vehicle = first_;
        unsigned int counter = 0;

        cout << "Vehicle(s) ";
        while (current_vehicle != nullptr && counter < cycle_){
            cout << current_vehicle->reg_num << " ";
            counter++;
            current_vehicle = current_vehicle->next;
        }

        cout << "can go on" << endl;
        return;

    } else {
        cout << "RED: ";

        if (is_empty_){
            cout << "No vehicles waiting in traffic lights"<< endl;
            return;
        }

        cout << "Vehicle(s) ";

        Vehicle* current_vehicle = first_;
        while (current_vehicle != nullptr){
            cout << current_vehicle->reg_num << " ";
            current_vehicle = current_vehicle->next;
        }

        cout << "waiting in traffic lights" << endl;

    }
}

void Queue::dequeue_()
{
    Vehicle* new_first = first_->next;
    delete first_;
    first_ = new_first;


}
