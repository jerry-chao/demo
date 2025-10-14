import 'package:flutter/material.dart';
import 'package:get/get.dart';
import '../controllers/car_controller.dart';
import '../models/car.dart';
import '../utils/constants.dart';

class CarDetailsPage extends StatelessWidget {
  const CarDetailsPage({Key? key}) : super(key: key);

  @override
  Widget build(BuildContext context) {
    final Car car = Get.arguments as Car;
    final CarController carController = Get.find<CarController>();

    return Scaffold(
      backgroundColor: const Color(AppConstants.backgroundColor),
      appBar: AppBar(
        title: Text(
          car.fullName,
          style: const TextStyle(
            fontSize: AppConstants.fontSizeLarge,
            fontWeight: FontWeight.bold,
          ),
        ),
        backgroundColor: const Color(AppConstants.primaryColor),
        foregroundColor: Colors.white,
        elevation: 2,
        actions: [
          IconButton(
            icon: const Icon(Icons.edit),
            onPressed: () => Get.toNamed('/edit-car', arguments: car),
            tooltip: 'Edit Car',
          ),
          IconButton(
            icon: const Icon(Icons.settings_remote),
            onPressed: () {
              carController.selectCar(car);
              Get.toNamed('/car-control');
            },
            tooltip: 'Control Car',
          ),
        ],
      ),
      body: SingleChildScrollView(
        padding: const EdgeInsets.all(AppConstants.paddingMedium),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            // Car Image
            _buildCarImage(car),
            const SizedBox(height: AppConstants.marginLarge),
            
            // Basic Information
            _buildBasicInfo(car),
            const SizedBox(height: AppConstants.marginLarge),
            
            // Current Status
            _buildCurrentStatus(car),
            const SizedBox(height: AppConstants.marginLarge),
            
            // Specifications
            _buildSpecifications(car),
            const SizedBox(height: AppConstants.marginLarge),
            
            // Features
            _buildFeatures(car),
            const SizedBox(height: AppConstants.marginLarge),
            
            // Description
            if (car.description?.isNotEmpty ?? false)
              _buildDescription(car),
          ],
        ),
      ),
      bottomNavigationBar: _buildBottomActions(car, carController),
    );
  }

  Widget _buildCarImage(Car car) {
    return Container(
      width: double.infinity,
      height: 200,
      decoration: BoxDecoration(
        color: Colors.grey[200],
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
        border: Border.all(color: Colors.grey[300]!),
      ),
      child: ClipRRect(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
        child: car.imageUrl != null
            ? Image.network(
                car.imageUrl!,
                fit: BoxFit.cover,
                errorBuilder: (context, error, stackTrace) => _buildPlaceholderImage(),
              )
            : _buildPlaceholderImage(),
      ),
    );
  }

  Widget _buildPlaceholderImage() {
    return Container(
      color: Colors.grey[100],
      child: Icon(
        Icons.directions_car,
        size: 80,
        color: Colors.grey[400],
      ),
    );
  }

  Widget _buildBasicInfo(Car car) {
    return Card(
      elevation: 2,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
      ),
      child: Padding(
        padding: const EdgeInsets.all(AppConstants.paddingLarge),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            const Text(
              'Basic Information',
              style: TextStyle(
                fontSize: AppConstants.fontSizeLarge,
                fontWeight: FontWeight.bold,
              ),
            ),
            const SizedBox(height: AppConstants.marginMedium),
            _buildInfoRow('Brand', car.brand),
            _buildInfoRow('Model', car.model),
            _buildInfoRow('Year', car.year.toString()),
            _buildInfoRow('Color', car.color),
            _buildInfoRow('Price', car.priceString),
            _buildInfoRow('Condition', car.condition),
          ],
        ),
      ),
    );
  }

  Widget _buildCurrentStatus(Car car) {
    return Card(
      elevation: 2,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
      ),
      child: Padding(
        padding: const EdgeInsets.all(AppConstants.paddingLarge),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            const Text(
              'Current Status',
              style: TextStyle(
                fontSize: AppConstants.fontSizeLarge,
                fontWeight: FontWeight.bold,
              ),
            ),
            const SizedBox(height: AppConstants.marginMedium),
            Row(
              children: [
                Expanded(
                  child: _buildStatusIndicator(
                    'Engine',
                    car.isEngineOn ? 'Running' : 'Off',
                    car.isEngineOn ? Icons.power : Icons.power_off,
                    car.isEngineOn 
                        ? const Color(AppConstants.engineOnColor)
                        : Colors.grey[600]!,
                  ),
                ),
                Expanded(
                  child: _buildStatusIndicator(
                    'Lock',
                    car.isLocked ? 'Locked' : 'Unlocked',
                    car.isLocked ? Icons.lock : Icons.lock_open,
                    car.isLocked 
                        ? const Color(AppConstants.lockedColor)
                        : const Color(AppConstants.unlockedColor),
                  ),
                ),
              ],
            ),
            const SizedBox(height: AppConstants.marginMedium),
            Row(
              children: [
                Expanded(
                  child: _buildStatusBar('Fuel', car.fuelLevel, const Color(AppConstants.secondaryColor)),
                ),
                const SizedBox(width: AppConstants.marginMedium),
                if (car.isElectric || car.isHybrid)
                  Expanded(
                    child: _buildStatusBar('Battery', car.batteryLevel, const Color(AppConstants.engineOnColor)),
                  ),
              ],
            ),
          ],
        ),
      ),
    );
  }

  Widget _buildSpecifications(Car car) {
    return Card(
      elevation: 2,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
      ),
      child: Padding(
        padding: const EdgeInsets.all(AppConstants.paddingLarge),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            const Text(
              'Specifications',
              style: TextStyle(
                fontSize: AppConstants.fontSizeLarge,
                fontWeight: FontWeight.bold,
              ),
            ),
            const SizedBox(height: AppConstants.marginMedium),
            _buildInfoRow('Fuel Type', car.fuelType),
            _buildInfoRow('Engine Size', '${car.engineSize}L'),
            _buildInfoRow('Transmission', car.transmission),
            _buildInfoRow('Mileage', '${car.mileage} km'),
            _buildInfoRow('Current Gear', car.currentGear),
            _buildInfoRow('Speed', car.speedString),
            _buildInfoRow('Temperature', car.temperatureString),
          ],
        ),
      ),
    );
  }

  Widget _buildFeatures(Car car) {
    if (car.features.isEmpty) {
      return const SizedBox.shrink();
    }

    return Card(
      elevation: 2,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
      ),
      child: Padding(
        padding: const EdgeInsets.all(AppConstants.paddingLarge),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            const Text(
              'Features',
              style: TextStyle(
                fontSize: AppConstants.fontSizeLarge,
                fontWeight: FontWeight.bold,
              ),
            ),
            const SizedBox(height: AppConstants.marginMedium),
            Wrap(
              spacing: 8,
              runSpacing: 8,
              children: car.features.map((feature) {
                return Chip(
                  label: Text(
                    feature,
                    style: const TextStyle(fontSize: AppConstants.fontSizeSmall),
                  ),
                  backgroundColor: const Color(AppConstants.primaryColor).withOpacity(0.1),
                  side: const BorderSide(
                    color: Color(AppConstants.primaryColor),
                    width: 1,
                  ),
                );
              }).toList(),
            ),
          ],
        ),
      ),
    );
  }

  Widget _buildDescription(Car car) {
    return Card(
      elevation: 2,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
      ),
      child: Padding(
        padding: const EdgeInsets.all(AppConstants.paddingLarge),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            const Text(
              'Description',
              style: TextStyle(
                fontSize: AppConstants.fontSizeLarge,
                fontWeight: FontWeight.bold,
              ),
            ),
            const SizedBox(height: AppConstants.marginMedium),
            Text(
              car.description!,
              style: TextStyle(
                fontSize: AppConstants.fontSizeMedium,
                color: Colors.grey[700],
                height: 1.5,
              ),
            ),
          ],
        ),
      ),
    );
  }

  Widget _buildInfoRow(String label, String value) {
    return Padding(
      padding: const EdgeInsets.symmetric(vertical: 4),
      child: Row(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          SizedBox(
            width: 120,
            child: Text(
              label,
              style: TextStyle(
                fontSize: AppConstants.fontSizeMedium,
                color: Colors.grey[600],
                fontWeight: FontWeight.w500,
              ),
            ),
          ),
          const Text(': '),
          Expanded(
            child: Text(
              value,
              style: const TextStyle(
                fontSize: AppConstants.fontSizeMedium,
                fontWeight: FontWeight.w600,
              ),
            ),
          ),
        ],
      ),
    );
  }

  Widget _buildStatusIndicator(String label, String status, IconData icon, Color color) {
    return Column(
      children: [
        Icon(icon, color: color, size: 32),
        const SizedBox(height: 8),
        Text(
          label,
          style: TextStyle(
            fontSize: AppConstants.fontSizeSmall,
            color: Colors.grey[600],
          ),
        ),
        Text(
          status,
          style: TextStyle(
            fontSize: AppConstants.fontSizeMedium,
            color: color,
            fontWeight: FontWeight.bold,
          ),
        ),
      ],
    );
  }

  Widget _buildStatusBar(String label, double value, Color color) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Row(
          mainAxisAlignment: MainAxisAlignment.spaceBetween,
          children: [
            Text(
              label,
              style: TextStyle(
                fontSize: AppConstants.fontSizeSmall,
                color: Colors.grey[600],
              ),
            ),
            Text(
              '${value.toStringAsFixed(0)}%',
              style: TextStyle(
                fontSize: AppConstants.fontSizeSmall,
                color: color,
                fontWeight: FontWeight.bold,
              ),
            ),
          ],
        ),
        const SizedBox(height: 4),
        LinearProgressIndicator(
          value: value / 100,
          backgroundColor: Colors.grey[300],
          valueColor: AlwaysStoppedAnimation<Color>(color),
          minHeight: 6,
        ),
      ],
    );
  }

  Widget _buildBottomActions(Car car, CarController carController) {
    return Container(
      padding: const EdgeInsets.all(AppConstants.paddingMedium),
      decoration: BoxDecoration(
        color: Colors.white,
        boxShadow: [
          BoxShadow(
            color: Colors.black.withOpacity(0.1),
            blurRadius: 10,
            offset: const Offset(0, -5),
          ),
        ],
      ),
      child: Row(
        children: [
          Expanded(
            child: OutlinedButton.icon(
              onPressed: () => Get.toNamed('/edit-car', arguments: car),
              icon: const Icon(Icons.edit),
              label: const Text('Edit'),
              style: OutlinedButton.styleFrom(
                foregroundColor: const Color(AppConstants.primaryColor),
                side: const BorderSide(color: Color(AppConstants.primaryColor)),
                padding: const EdgeInsets.symmetric(vertical: 12),
              ),
            ),
          ),
          const SizedBox(width: AppConstants.marginMedium),
          Expanded(
            child: ElevatedButton.icon(
              onPressed: () {
                carController.selectCar(car);
                Get.toNamed('/car-control');
              },
              icon: const Icon(Icons.settings_remote),
              label: const Text('Control'),
              style: ElevatedButton.styleFrom(
                backgroundColor: const Color(AppConstants.primaryColor),
                foregroundColor: Colors.white,
                padding: const EdgeInsets.symmetric(vertical: 12),
              ),
            ),
          ),
        ],
      ),
    );
  }
}