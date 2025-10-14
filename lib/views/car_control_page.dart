import 'package:flutter/material.dart';
import 'package:get/get.dart';
import '../controllers/car_controller.dart';
import '../utils/constants.dart';

class CarControlPage extends StatelessWidget {
  const CarControlPage({Key? key}) : super(key: key);

  @override
  Widget build(BuildContext context) {
    final CarController carController = Get.find<CarController>();

    return Scaffold(
      backgroundColor: Colors.black,
      appBar: AppBar(
        title: const Text(
          'Car Control',
          style: TextStyle(
            color: Colors.white,
            fontWeight: FontWeight.bold,
          ),
        ),
        backgroundColor: Colors.black,
        elevation: 0,
        leading: IconButton(
          icon: const Icon(Icons.arrow_back, color: Colors.white),
          onPressed: () => Get.back(),
        ),
      ),
      body: Obx(() {
        if (carController.selectedCar == null) {
          return _buildNoCarSelected();
        }
        
        return SingleChildScrollView(
          padding: const EdgeInsets.all(AppConstants.paddingMedium),
          child: Column(
            children: [
              // Car Info Header
              _buildCarInfoHeader(carController),
              const SizedBox(height: AppConstants.marginLarge),
              
              // Main Control Dashboard
              _buildMainDashboard(carController),
              const SizedBox(height: AppConstants.marginLarge),
              
              // Speed and Temperature Controls
              _buildSpeedAndTempControls(carController),
              const SizedBox(height: AppConstants.marginLarge),
              
              // Control Buttons Grid
              _buildControlButtonsGrid(carController),
              const SizedBox(height: AppConstants.marginLarge),
              
              // Additional Controls
              _buildAdditionalControls(carController),
            ],
          ),
        );
      }),
    );
  }

  Widget _buildNoCarSelected() {
    return Center(
      child: Column(
        mainAxisAlignment: MainAxisAlignment.center,
        children: [
          Icon(
            Icons.directions_car_outlined,
            size: 80,
            color: Colors.grey[600],
          ),
          const SizedBox(height: AppConstants.marginLarge),
          Text(
            'No Car Selected',
            style: TextStyle(
              fontSize: AppConstants.fontSizeXLarge,
              color: Colors.grey[400],
              fontWeight: FontWeight.bold,
            ),
          ),
          const SizedBox(height: AppConstants.marginMedium),
          Text(
            'Please select a car to control',
            style: TextStyle(
              fontSize: AppConstants.fontSizeMedium,
              color: Colors.grey[600],
            ),
          ),
          const SizedBox(height: AppConstants.marginLarge),
          ElevatedButton(
            onPressed: () => Get.toNamed('/cars'),
            style: ElevatedButton.styleFrom(
              backgroundColor: const Color(AppConstants.primaryColor),
              foregroundColor: Colors.white,
              padding: const EdgeInsets.symmetric(
                horizontal: AppConstants.paddingLarge,
                vertical: AppConstants.paddingMedium,
              ),
            ),
            child: const Text('Select Car'),
          ),
        ],
      ),
    );
  }

  Widget _buildCarInfoHeader(CarController carController) {
    return Container(
      width: double.infinity,
      padding: const EdgeInsets.all(AppConstants.paddingLarge),
      decoration: BoxDecoration(
        gradient: LinearGradient(
          colors: [
            const Color(AppConstants.primaryColor).withOpacity(0.8),
            const Color(AppConstants.darkPrimaryColor),
          ],
          begin: Alignment.topLeft,
          end: Alignment.bottomRight,
        ),
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
        boxShadow: [
          BoxShadow(
            color: const Color(AppConstants.primaryColor).withOpacity(0.3),
            blurRadius: 20,
            offset: const Offset(0, 10),
          ),
        ],
      ),
      child: Column(
        children: [
          Text(
            carController.selectedCar!.fullName,
            style: const TextStyle(
              color: Colors.white,
              fontSize: AppConstants.fontSizeXXLarge,
              fontWeight: FontWeight.bold,
            ),
            textAlign: TextAlign.center,
          ),
          const SizedBox(height: AppConstants.marginSmall),
          Text(
            '${carController.selectedCar!.color} • ${carController.selectedCar!.fuelType}',
            style: TextStyle(
              color: Colors.white.withOpacity(0.8),
              fontSize: AppConstants.fontSizeMedium,
            ),
          ),
        ],
      ),
    );
  }

  Widget _buildMainDashboard(CarController carController) {
    return Container(
      padding: const EdgeInsets.all(AppConstants.paddingLarge),
      decoration: BoxDecoration(
        color: Colors.grey[900],
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
        border: Border.all(
          color: carController.isEngineOn 
              ? const Color(AppConstants.engineOnColor) 
              : Colors.grey[700]!,
          width: 2,
        ),
      ),
      child: Column(
        children: [
          // Engine Status Circle
          Container(
            width: 120,
            height: 120,
            decoration: BoxDecoration(
              shape: BoxShape.circle,
              color: carController.isEngineOn 
                  ? const Color(AppConstants.engineOnColor).withOpacity(0.2)
                  : Colors.grey[800],
              border: Border.all(
                color: carController.isEngineOn 
                    ? const Color(AppConstants.engineOnColor)
                    : Colors.grey[600]!,
                width: 3,
              ),
            ),
            child: Center(
              child: Column(
                mainAxisAlignment: MainAxisAlignment.center,
                children: [
                  Icon(
                    carController.isEngineOn ? Icons.power : Icons.power_off,
                    color: carController.isEngineOn 
                        ? const Color(AppConstants.engineOnColor)
                        : Colors.grey[500],
                    size: 40,
                  ),
                  const SizedBox(height: 8),
                  Text(
                    carController.isEngineOn ? 'ENGINE ON' : 'ENGINE OFF',
                    style: TextStyle(
                      color: carController.isEngineOn 
                          ? const Color(AppConstants.engineOnColor)
                          : Colors.grey[500],
                      fontSize: AppConstants.fontSizeSmall,
                      fontWeight: FontWeight.bold,
                    ),
                  ),
                ],
              ),
            ),
          ),
          
          const SizedBox(height: AppConstants.marginLarge),
          
          // Status Row
          Row(
            mainAxisAlignment: MainAxisAlignment.spaceEvenly,
            children: [
              _buildStatusIndicator(
                'SPEED',
                carController.speedString,
                carController.isEngineOn 
                    ? const Color(AppConstants.engineOnColor)
                    : Colors.grey[500]!,
              ),
              _buildStatusIndicator(
                'GEAR',
                carController.currentGear,
                carController.isEngineOn 
                    ? const Color(AppConstants.primaryColor)
                    : Colors.grey[500]!,
              ),
              _buildStatusIndicator(
                'TEMP',
                carController.temperatureString,
                carController.temperature > 90 
                    ? const Color(AppConstants.errorColor)
                    : Colors.grey[500]!,
              ),
            ],
          ),
        ],
      ),
    );
  }

  Widget _buildStatusIndicator(String label, String value, Color color) {
    return Column(
      children: [
        Text(
          value,
          style: TextStyle(
            color: color,
            fontSize: AppConstants.fontSizeLarge,
            fontWeight: FontWeight.bold,
          ),
        ),
        const SizedBox(height: 4),
        Text(
          label,
          style: TextStyle(
            color: Colors.grey[600],
            fontSize: AppConstants.fontSizeSmall,
          ),
        ),
      ],
    );
  }

  Widget _buildSpeedAndTempControls(CarController carController) {
    return Row(
      children: [
        // Speed Control
        Expanded(
          child: _buildSliderControl(
            'Speed Control',
            carController.speed,
            0,
            200,
            Icons.speed,
            carController.isEngineOn 
                ? const Color(AppConstants.engineOnColor)
                : Colors.grey[700]!,
            carController.isEngineOn 
                ? (value) => carController.setSpeed(value)
                : null,
          ),
        ),
        const SizedBox(width: AppConstants.marginMedium),
        
        // AC Temperature Control
        Expanded(
          child: _buildSliderControl(
            'AC Temperature',
            carController.airConditioningTemp,
            16,
            30,
            Icons.ac_unit,
            carController.airConditioningOn 
                ? const Color(AppConstants.airConditioningOnColor)
                : Colors.grey[700]!,
            carController.airConditioningOn 
                ? (value) => carController.setAirConditioningTemp(value)
                : null,
          ),
        ),
      ],
    );
  }

  Widget _buildSliderControl(
    String title, 
    double value, 
    double min, 
    double max,
    IconData icon,
    Color color,
    Function(double)? onChanged,
  ) {
    return Container(
      padding: const EdgeInsets.all(AppConstants.paddingMedium),
      decoration: BoxDecoration(
        color: Colors.grey[900],
        borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
        border: Border.all(color: color.withOpacity(0.3)),
      ),
      child: Column(
        children: [
          Row(
            children: [
              Icon(icon, color: color, size: 20),
              const SizedBox(width: 8),
              Text(
                title,
                style: TextStyle(
                  color: Colors.grey[300],
                  fontSize: AppConstants.fontSizeSmall,
                  fontWeight: FontWeight.w500,
                ),
              ),
            ],
          ),
          const SizedBox(height: AppConstants.marginMedium),
          Text(
            value.toStringAsFixed(0),
            style: TextStyle(
              color: color,
              fontSize: AppConstants.fontSizeLarge,
              fontWeight: FontWeight.bold,
            ),
          ),
          SliderTheme(
            data: SliderTheme.of(Get.context!).copyWith(
              activeTrackColor: color,
              inactiveTrackColor: color.withOpacity(0.3),
              thumbColor: color,
              overlayColor: color.withOpacity(0.2),
            ),
            child: Slider(
              value: value,
              min: min,
              max: max,
              onChanged: onChanged,
            ),
          ),
        ],
      ),
    );
  }

  Widget _buildControlButtonsGrid(CarController carController) {
    return GridView.count(
      shrinkWrap: true,
      physics: const NeverScrollableScrollPhysics(),
      crossAxisCount: 2,
      mainAxisSpacing: AppConstants.marginMedium,
      crossAxisSpacing: AppConstants.marginMedium,
      childAspectRatio: 1.5,
      children: [
        _buildControlButton(
          'Engine',
          carController.isEngineOn ? Icons.power : Icons.power_off,
          carController.isEngineOn 
              ? const Color(AppConstants.engineOnColor)
              : Colors.grey[600]!,
          () => carController.toggleEngine(),
          isActive: carController.isEngineOn,
        ),
        _buildControlButton(
          carController.isLocked ? 'Unlock' : 'Lock',
          carController.isLocked ? Icons.lock : Icons.lock_open,
          carController.isLocked 
              ? const Color(AppConstants.lockedColor)
              : const Color(AppConstants.unlockedColor),
          () => carController.toggleLock(),
          isActive: !carController.isLocked,
        ),
        _buildControlButton(
          'Lights',
          carController.lightsOn ? Icons.lightbulb : Icons.lightbulb_outline,
          carController.lightsOn 
              ? const Color(AppConstants.lightsOnColor)
              : Colors.grey[600]!,
          () => carController.toggleLights(),
          isActive: carController.lightsOn,
        ),
        _buildControlButton(
          'A/C',
          carController.airConditioningOn ? Icons.ac_unit : Icons.ac_unit,
          carController.airConditioningOn 
              ? const Color(AppConstants.airConditioningOnColor)
              : Colors.grey[600]!,
          () => carController.toggleAirConditioning(),
          isActive: carController.airConditioningOn,
        ),
        _buildControlButton(
          'Alarm',
          carController.alarmOn ? Icons.security : Icons.security,
          carController.alarmOn 
              ? const Color(AppConstants.alarmOnColor)
              : Colors.grey[600]!,
          () => carController.toggleAlarm(),
          isActive: carController.alarmOn,
        ),
        _buildControlButton(
          'GPS',
          carController.gpsOn ? Icons.gps_fixed : Icons.gps_off,
          carController.gpsOn 
              ? const Color(AppConstants.gpsOnColor)
              : Colors.grey[600]!,
          () => carController.toggleGPS(),
          isActive: carController.gpsOn,
        ),
      ],
    );
  }

  Widget _buildControlButton(
    String title,
    IconData icon,
    Color color,
    VoidCallback onPressed,
    {bool isActive = false}
  ) {
    return Material(
      color: Colors.transparent,
      child: InkWell(
        onTap: onPressed,
        borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
        child: Container(
          decoration: BoxDecoration(
            color: isActive ? color.withOpacity(0.2) : Colors.grey[900],
            borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
            border: Border.all(
              color: isActive ? color : Colors.grey[700]!,
              width: isActive ? 2 : 1,
            ),
          ),
          child: Column(
            mainAxisAlignment: MainAxisAlignment.center,
            children: [
              Icon(
                icon,
                color: color,
                size: 32,
              ),
              const SizedBox(height: 8),
              Text(
                title,
                style: TextStyle(
                  color: isActive ? color : Colors.grey[400],
                  fontSize: AppConstants.fontSizeMedium,
                  fontWeight: FontWeight.w600,
                ),
              ),
            ],
          ),
        ),
      ),
    );
  }

  Widget _buildAdditionalControls(CarController carController) {
    return Container(
      width: double.infinity,
      padding: const EdgeInsets.all(AppConstants.paddingLarge),
      decoration: BoxDecoration(
        color: Colors.grey[900],
        borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
      ),
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          Text(
            'Vehicle Status',
            style: TextStyle(
              color: Colors.grey[300],
              fontSize: AppConstants.fontSizeLarge,
              fontWeight: FontWeight.bold,
            ),
          ),
          const SizedBox(height: AppConstants.marginMedium),
          
          // Fuel Level
          _buildStatusBar(
            'Fuel Level',
            carController.fuelLevel,
            const Color(AppConstants.secondaryColor),
            Icons.local_gas_station,
          ),
          const SizedBox(height: AppConstants.marginMedium),
          
          // Battery Level (for electric/hybrid cars)
          if (carController.selectedCar!.isElectric || carController.selectedCar!.isHybrid)
            _buildStatusBar(
              'Battery Level',
              carController.batteryLevel,
              const Color(AppConstants.engineOnColor),
              Icons.battery_charging_full,
            ),
        ],
      ),
    );
  }

  Widget _buildStatusBar(String label, double value, Color color, IconData icon) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Row(
          children: [
            Icon(icon, color: color, size: 20),
            const SizedBox(width: 8),
            Text(
              label,
              style: TextStyle(
                color: Colors.grey[300],
                fontSize: AppConstants.fontSizeMedium,
                fontWeight: FontWeight.w500,
              ),
            ),
            const Spacer(),
            Text(
              '${value.toStringAsFixed(0)}%',
              style: TextStyle(
                color: color,
                fontSize: AppConstants.fontSizeMedium,
                fontWeight: FontWeight.bold,
              ),
            ),
          ],
        ),
        const SizedBox(height: 8),
        LinearProgressIndicator(
          value: value / 100,
          backgroundColor: Colors.grey[700],
          valueColor: AlwaysStoppedAnimation<Color>(color),
          minHeight: 8,
        ),
      ],
    );
  }
}