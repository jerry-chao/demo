import 'package:flutter/material.dart';
import 'package:get/get.dart';
import '../controllers/car_controller.dart';
import '../utils/constants.dart';
import '../widgets/car_card.dart';
import '../widgets/quick_stats_card.dart';
import '../widgets/recent_activity_card.dart';

class HomePage extends StatelessWidget {
  const HomePage({Key? key}) : super(key: key);

  @override
  Widget build(BuildContext context) {
    final CarController carController = Get.find<CarController>();

    return Scaffold(
      backgroundColor: const Color(AppConstants.backgroundColor),
      appBar: AppBar(
        title: const Text(
          AppConstants.appName,
          style: TextStyle(
            fontSize: AppConstants.fontSizeXLarge,
            fontWeight: FontWeight.bold,
          ),
        ),
        backgroundColor: const Color(AppConstants.primaryColor),
        foregroundColor: Colors.white,
        elevation: 2,
        centerTitle: true,
        actions: [
          IconButton(
            icon: const Icon(Icons.add),
            onPressed: () => Get.toNamed('/add-car'),
            tooltip: 'Add Car',
          ),
          IconButton(
            icon: const Icon(Icons.settings),
            onPressed: () => Get.toNamed('/settings'),
            tooltip: 'Settings',
          ),
        ],
      ),
      body: RefreshIndicator(
        onRefresh: () => carController.loadCars(),
        child: SingleChildScrollView(
          physics: const AlwaysScrollableScrollPhysics(),
          padding: const EdgeInsets.all(AppConstants.paddingMedium),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              // Welcome Section
              _buildWelcomeSection(),
              const SizedBox(height: AppConstants.marginLarge),
              
              // Quick Stats
              _buildQuickStats(carController),
              const SizedBox(height: AppConstants.marginLarge),
              
              // Quick Actions
              _buildQuickActions(),
              const SizedBox(height: AppConstants.marginLarge),
              
              // Selected Car Control Panel
              Obx(() {
                if (carController.selectedCar != null) {
                  return _buildSelectedCarPanel(carController);
                }
                return const SizedBox.shrink();
              }),
              
              // Recent Cars Section
              _buildRecentCarsSection(carController),
              const SizedBox(height: AppConstants.marginLarge),
              
              // Recent Activity
              _buildRecentActivity(),
            ],
          ),
        ),
      ),
      floatingActionButton: FloatingActionButton.extended(
        onPressed: () => Get.toNamed('/cars'),
        backgroundColor: const Color(AppConstants.primaryColor),
        foregroundColor: Colors.white,
        icon: const Icon(Icons.directions_car),
        label: const Text('View All Cars'),
      ),
    );
  }

  Widget _buildWelcomeSection() {
    return Container(
      width: double.infinity,
      padding: const EdgeInsets.all(AppConstants.paddingLarge),
      decoration: BoxDecoration(
        gradient: const LinearGradient(
          colors: [
            Color(AppConstants.primaryColor),
            Color(AppConstants.darkPrimaryColor),
          ],
          begin: Alignment.topLeft,
          end: Alignment.bottomRight,
        ),
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
        boxShadow: [
          BoxShadow(
            color: Colors.black.withOpacity(0.1),
            blurRadius: 10,
            offset: const Offset(0, 5),
          ),
        ],
      ),
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          const Text(
            'Welcome to Car Manager',
            style: TextStyle(
              color: Colors.white,
              fontSize: AppConstants.fontSizeXLarge,
              fontWeight: FontWeight.bold,
            ),
          ),
          const SizedBox(height: AppConstants.marginSmall),
          const Text(
            'Manage and control your vehicles with ease',
            style: TextStyle(
              color: Colors.white70,
              fontSize: AppConstants.fontSizeMedium,
            ),
          ),
          const SizedBox(height: AppConstants.marginMedium),
          Row(
            children: [
              const Icon(
                Icons.directions_car,
                color: Colors.white,
                size: 24,
              ),
              const SizedBox(width: AppConstants.marginSmall),
              const Text(
                'Smart Car Control',
                style: TextStyle(
                  color: Colors.white,
                  fontSize: AppConstants.fontSizeMedium,
                  fontWeight: FontWeight.w500,
                ),
              ),
            ],
          ),
        ],
      ),
    );
  }

  Widget _buildQuickStats(CarController carController) {
    return Obx(() {
      final totalCars = carController.cars.length;
      final runningCars = carController.cars.where((car) => car.isEngineOn).length;
      final lockedCars = carController.cars.where((car) => car.isLocked).length;
      final avgFuelLevel = carController.cars.isEmpty 
          ? 0.0 
          : carController.cars.map((car) => car.fuelLevel).reduce((a, b) => a + b) / totalCars;

      return Row(
        children: [
          Expanded(
            child: QuickStatsCard(
              title: 'Total Cars',
              value: totalCars.toString(),
              icon: Icons.directions_car,
              color: const Color(AppConstants.primaryColor),
            ),
          ),
          const SizedBox(width: AppConstants.marginMedium),
          Expanded(
            child: QuickStatsCard(
              title: 'Running',
              value: runningCars.toString(),
              icon: Icons.power,
              color: const Color(AppConstants.engineOnColor),
            ),
          ),
          const SizedBox(width: AppConstants.marginMedium),
          Expanded(
            child: QuickStatsCard(
              title: 'Locked',
              value: lockedCars.toString(),
              icon: Icons.lock,
              color: const Color(AppConstants.lockedColor),
            ),
          ),
          const SizedBox(width: AppConstants.marginMedium),
          Expanded(
            child: QuickStatsCard(
              title: 'Avg Fuel',
              value: '${avgFuelLevel.toStringAsFixed(0)}%',
              icon: Icons.local_gas_station,
              color: const Color(AppConstants.secondaryColor),
            ),
          ),
        ],
      );
    });
  }

  Widget _buildQuickActions() {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        const Text(
          'Quick Actions',
          style: TextStyle(
            fontSize: AppConstants.fontSizeLarge,
            fontWeight: FontWeight.bold,
          ),
        ),
        const SizedBox(height: AppConstants.marginMedium),
        Row(
          children: [
            Expanded(
              child: _buildActionButton(
                'Add Car',
                Icons.add_circle,
                const Color(AppConstants.primaryColor),
                () => Get.toNamed('/add-car'),
              ),
            ),
            const SizedBox(width: AppConstants.marginMedium),
            Expanded(
              child: _buildActionButton(
                'View All',
                Icons.list,
                const Color(AppConstants.secondaryColor),
                () => Get.toNamed('/cars'),
              ),
            ),
            const SizedBox(width: AppConstants.marginMedium),
            Expanded(
              child: _buildActionButton(
                'Control',
                Icons.control_camera,
                const Color(AppConstants.engineOnColor),
                () => Get.toNamed('/car-control'),
              ),
            ),
          ],
        ),
      ],
    );
  }

  Widget _buildActionButton(String title, IconData icon, Color color, VoidCallback onPressed) {
    return Material(
      elevation: 2,
      borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
      child: InkWell(
        onTap: onPressed,
        borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
        child: Container(
          padding: const EdgeInsets.all(AppConstants.paddingMedium),
          decoration: BoxDecoration(
            color: Colors.white,
            borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
          ),
          child: Column(
            children: [
              Icon(
                icon,
                size: 32,
                color: color,
              ),
              const SizedBox(height: AppConstants.marginSmall),
              Text(
                title,
                style: TextStyle(
                  fontSize: AppConstants.fontSizeMedium,
                  fontWeight: FontWeight.w500,
                  color: color,
                ),
                textAlign: TextAlign.center,
              ),
            ],
          ),
        ),
      ),
    );
  }

  Widget _buildSelectedCarPanel(CarController carController) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        const Text(
          'Selected Car Control',
          style: TextStyle(
            fontSize: AppConstants.fontSizeLarge,
            fontWeight: FontWeight.bold,
          ),
        ),
        const SizedBox(height: AppConstants.marginMedium),
        Container(
          width: double.infinity,
          padding: const EdgeInsets.all(AppConstants.paddingLarge),
          decoration: BoxDecoration(
            color: Colors.white,
            borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
            boxShadow: [
              BoxShadow(
                color: Colors.black.withOpacity(0.1),
                blurRadius: 10,
                offset: const Offset(0, 5),
              ),
            ],
          ),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              Text(
                carController.selectedCar!.fullName,
                style: const TextStyle(
                  fontSize: AppConstants.fontSizeLarge,
                  fontWeight: FontWeight.bold,
                ),
              ),
              const SizedBox(height: AppConstants.marginMedium),
              Row(
                children: [
                  Expanded(
                    child: _buildControlButton(
                      carController.isEngineOn ? 'Stop Engine' : 'Start Engine',
                      carController.isEngineOn ? Icons.stop : Icons.play_arrow,
                      carController.isEngineOn 
                          ? const Color(AppConstants.errorColor)
                          : const Color(AppConstants.engineOnColor),
                      () => carController.toggleEngine(),
                    ),
                  ),
                  const SizedBox(width: AppConstants.marginMedium),
                  Expanded(
                    child: _buildControlButton(
                      carController.isLocked ? 'Unlock' : 'Lock',
                      carController.isLocked ? Icons.lock_open : Icons.lock,
                      carController.isLocked 
                          ? const Color(AppConstants.lockedColor)
                          : const Color(AppConstants.unlockedColor),
                      () => carController.toggleLock(),
                    ),
                  ),
                ],
              ),
              const SizedBox(height: AppConstants.marginMedium),
              ElevatedButton(
                onPressed: () => Get.toNamed('/car-control'),
                style: ElevatedButton.styleFrom(
                  backgroundColor: const Color(AppConstants.primaryColor),
                  foregroundColor: Colors.white,
                  minimumSize: const Size(double.infinity, 48),
                  shape: RoundedRectangleBorder(
                    borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
                  ),
                ),
                child: const Text(
                  'Full Control Panel',
                  style: TextStyle(fontSize: AppConstants.fontSizeMedium),
                ),
              ),
            ],
          ),
        ),
        const SizedBox(height: AppConstants.marginLarge),
      ],
    );
  }

  Widget _buildControlButton(String title, IconData icon, Color color, VoidCallback onPressed) {
    return ElevatedButton.icon(
      onPressed: onPressed,
      icon: Icon(icon, size: 20),
      label: Text(title),
      style: ElevatedButton.styleFrom(
        backgroundColor: color,
        foregroundColor: Colors.white,
        minimumSize: const Size(double.infinity, 48),
        shape: RoundedRectangleBorder(
          borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
        ),
      ),
    );
  }

  Widget _buildRecentCarsSection(CarController carController) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Row(
          mainAxisAlignment: MainAxisAlignment.spaceBetween,
          children: [
            const Text(
              'Recent Cars',
              style: TextStyle(
                fontSize: AppConstants.fontSizeLarge,
                fontWeight: FontWeight.bold,
              ),
            ),
            TextButton(
              onPressed: () => Get.toNamed('/cars'),
              child: const Text(
                'View All',
                style: TextStyle(
                  color: Color(AppConstants.primaryColor),
                  fontSize: AppConstants.fontSizeMedium,
                ),
              ),
            ),
          ],
        ),
        const SizedBox(height: AppConstants.marginMedium),
        Obx(() {
          if (carController.isLoading) {
            return const Center(
              child: CircularProgressIndicator(),
            );
          }
          
          if (carController.cars.isEmpty) {
            return _buildEmptyState();
          }
          
          final recentCars = carController.cars.take(3).toList();
          
          return Column(
            children: recentCars.map((car) => Padding(
              padding: const EdgeInsets.only(bottom: AppConstants.marginMedium),
              child: CarCard(
                car: car,
                onTap: () {
                  carController.selectCar(car);
                  Get.toNamed('/car-details', arguments: car);
                },
                onControlTap: () {
                  carController.selectCar(car);
                  Get.toNamed('/car-control');
                },
              ),
            )).toList(),
          );
        }),
      ],
    );
  }

  Widget _buildRecentActivity() {
    return const Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Text(
          'Recent Activity',
          style: TextStyle(
            fontSize: AppConstants.fontSizeLarge,
            fontWeight: FontWeight.bold,
          ),
        ),
        SizedBox(height: AppConstants.marginMedium),
        RecentActivityCard(),
      ],
    );
  }

  Widget _buildEmptyState() {
    return Container(
      width: double.infinity,
      padding: const EdgeInsets.all(AppConstants.paddingXLarge),
      decoration: BoxDecoration(
        color: Colors.white,
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
        boxShadow: [
          BoxShadow(
            color: Colors.black.withOpacity(0.1),
            blurRadius: 10,
            offset: const Offset(0, 5),
          ),
        ],
      ),
      child: Column(
        children: [
          Icon(
            Icons.directions_car_outlined,
            size: 80,
            color: Colors.grey[400],
          ),
          const SizedBox(height: AppConstants.marginMedium),
          Text(
            'No Cars Added Yet',
            style: TextStyle(
              fontSize: AppConstants.fontSizeLarge,
              fontWeight: FontWeight.bold,
              color: Colors.grey[600],
            ),
          ),
          const SizedBox(height: AppConstants.marginSmall),
          Text(
            'Add your first car to get started with car management',
            style: TextStyle(
              fontSize: AppConstants.fontSizeMedium,
              color: Colors.grey[500],
            ),
            textAlign: TextAlign.center,
          ),
          const SizedBox(height: AppConstants.marginLarge),
          ElevatedButton.icon(
            onPressed: () => Get.toNamed('/add-car'),
            icon: const Icon(Icons.add),
            label: const Text('Add Your First Car'),
            style: ElevatedButton.styleFrom(
              backgroundColor: const Color(AppConstants.primaryColor),
              foregroundColor: Colors.white,
              padding: const EdgeInsets.symmetric(
                horizontal: AppConstants.paddingLarge,
                vertical: AppConstants.paddingMedium,
              ),
              shape: RoundedRectangleBorder(
                borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
              ),
            ),
          ),
        ],
      ),
    );
  }
}