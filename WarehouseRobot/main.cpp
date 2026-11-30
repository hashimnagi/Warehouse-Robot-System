#include "ConsoleUI.h"
#include <iostream>
#include "Graph.h"
#include "RackMap.h"
#include "ChargingNetwork.h"
#include "UndoStack.h"
#include "InventoryManager.h"
#include "OrderManager.h"
#include "GraphMenu.h"
#include "RobotMenus.h"

using namespace std;

static UndoStack* globalUndoStack = NULL;
static Graph* globalWarehouse = NULL;

static void onQuantityChanged(const string& productID, const string& rackID, int oldQty, int newQty)
{
    if (globalUndoStack != NULL)
    {
        globalUndoStack->pushQuantityUpdate(productID, rackID, oldQty, newQty);
    }
}

static int warehouseDistanceLookup(const char* fromLocID, const char* toLocID)
{
    if (globalWarehouse != NULL && fromLocID != NULL && toLocID != NULL)
    {
        return globalWarehouse->getDistance(fromLocID, toLocID);
    }

    return -1;
}

static bool loadAllData(Graph& warehouse, RackLocationMap& rackMap, ChargingNetwork& network,
    InventoryManager& inventory, OrderManager& orders, RobotList& fleet)
{
    bool allLoaded = true;

    cout << "Loading warehouse data..." << endl;

    if (!warehouse.loadLocations("data/locations.txt"))
    {
        cout << "Failed to load locations." << endl;
        allLoaded = false;
    }

    if (!warehouse.loadPathways("data/pathways.txt"))
    {
        cout << "Failed to load pathways." << endl;
        allLoaded = false;
    }

    if (!rackMap.load("data/racks.txt", warehouse))
    {
        cout << "Failed to load rack map." << endl;
        allLoaded = false;
    }

    if (!network.load("data/chargers.txt", warehouse))
    {
        cout << "Failed to load charging stations." << endl;
        allLoaded = false;
    }

    if (!inventory.loadRacks("data/racks.txt"))
    {
        cout << "Failed to load inventory racks." << endl;
        allLoaded = false;
    }

    if (!inventory.loadProducts("data/products.txt"))
    {
        cout << "Failed to load products." << endl;
        allLoaded = false;
    }

    if (!inventory.loadInventory("data/inventory.txt"))
    {
        cout << "Failed to load inventory." << endl;
        allLoaded = false;
    }

    if (!orders.loadOrders("data/orders.txt"))
    {
        cout << "Failed to load orders." << endl;
        allLoaded = false;
    }

    if (!fleet.loadRobots("data/robots.txt"))
    {
        cout << "Failed to load robots." << endl;
        allLoaded = false;
    }

    cout << endl;

    if (allLoaded)
    {
        cout << "All data loaded successfully." << endl;
    }
    else
    {
        cout << "Some lines or files were rejected. Valid records were still loaded." << endl;
    }

    return allLoaded;
}

static int askMainChoice(int maxChoice)
{
    while (true)
    {
        string text;
        ConsoleUI::prompt("Control > ");

        if (!getline(cin, text))
        {
            return 0;
        }

        if (text == "help" || text == "status") return -1;

        if (text.length() == 1 && text[0] >= '0' && text[0] <= '0' + maxChoice)
        {
            return text[0] - '0';
        }

        cout << "Invalid choice. Enter a number from 0 to " << maxChoice << "." << endl;
    }
}

int main()
{
    Graph warehouse;
    RackLocationMap rackMap;
    ChargingNetwork network;
    UndoStack undoStack;
    InventoryManager inventory(warehouse);
    OrderManager orders(inventory);
    RobotList fleet(warehouse);
    PlanGenerator planner(warehouse, inventory, orders, fleet);
    Executor executor(warehouse, inventory, orders, fleet, planner);
    FleetSupport support(fleet, network, warehouse, inventory, undoStack);

    globalUndoStack = &undoStack;
    globalWarehouse = &warehouse;
    inventory.setDistanceLookup(warehouseDistanceLookup);
    inventory.setQuantityHistory(onQuantityChanged);

    ConsoleUI::heading("CONTROL CENTER", "Intelligent robot and automated order fulfillment");
    bool dataLoaded = loadAllData(warehouse, rackMap, network, inventory, orders, fleet);

    int choice = -1;

    while (choice != 0)
    {
        int robots = 0, available = 0, lowBattery = 0;
        for (const RobotNode* node = fleet.first(); node != NULL; node = node->next)
        {
            robots++;
            if (node->robot->getStatus() == AVAILABLE) available++;
            if (node->robot->needsCharging()) lowBattery++;
        }
        ConsoleUI::heading("OPERATIONS DASHBOARD", "CL2001 | Data Structures | Console control center");
        cout << "  Initial data: " << (dataLoaded ? "LOADED" : "CHECK WARNINGS") << endl;
        cout << "  Locations: " << warehouse.getLocationCount() << "   Pending orders: " << orders.queueSize() << endl;
        cout << "  Robots: " << robots << "   Available: " << available << "   Low battery: " << lowBattery << endl;
        ConsoleUI::rule();
        ConsoleUI::option("1", "Warehouse layout / graph", 6);
        ConsoleUI::option("2", "Product inventory / AVL", 6);
        ConsoleUI::option("3", "Customer orders / FIFO", 6);
        ConsoleUI::option("4", "Robot fleet / status", 6);
        ConsoleUI::option("5", "Process order / picking plan", 6);
        ConsoleUI::option("6", "Execute order / delivery", 6);
        ConsoleUI::option("7", "Charging management", 6);
        ConsoleUI::option("8", "Undo history", 6);
        ConsoleUI::option("0", "Exit system", 6);
        cout << "  help / status   Refresh this dashboard" << endl;
        ConsoleUI::rule();

        choice = askMainChoice(8);

        switch (choice)
        {
        case 1:
            showGraphMenu(warehouse, undoStack);
            break;
        case 2:
            inventory.showInventoryMenu();
            break;
        case 3:
            orders.showOrderMenu();
            break;
        case 4:
            showRobotMenu(fleet, undoStack);
            break;
        case 5:
            showPickingMenu(planner);
            break;
        case 6:
            showExecutionMenu(planner, executor);
            break;
        case 7:
            showFleetChargingMenu(support, network);
            break;
        case 8:
            showFleetUndoMenu(support, undoStack);
            break;
        case 0:
            cout << "Exiting the system. Goodbye." << endl;
            break;
        }
    }

    return 0;
}
