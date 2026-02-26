#include "OrderQueue.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <fstream>
#include <sstream>

OrderQueue::OrderQueue() : nextInsertionOrder(0), totalProcessed(0) {}