import 'package:flutter/material.dart';
import '../models/car.dart';
import '../utils/constants.dart';

class CarCard extends StatelessWidget {
  final Car car;
  final VoidCallback? onTap;
  final VoidCallback? onControlTap;
  final VoidCallback? onEditTap;
  final VoidCallback? onDeleteTap;
  final bool showControls;

  const CarCard({
    Key? key,
    required this.car,
    this.onTap,
    this.onControlTap,
    this.onEditTap,
    this.onDeleteTap,
    this.showControls = true,
  }) : super(key: key);

  @override
  Widget build(BuildContext context) {
    return Card(
      elevation: 4,
      margin: const EdgeInsets.only(bottom: AppConstants.marginMedium),
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
      ),
      child: InkWell(
        onTap: onTap,
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
        child: Container(
          padding: const EdgeInsets.all(AppConstants.paddingMedium),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              // Header with car image and basic info
              Row(
                children: [
                  // Car image placeholder
                  Container(
                    width: 80,
                    height: 60,
                    decoration: BoxDecoration(
                      color: const Color(AppConstants.backgroundColor),
                      borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
                      border: Border.all(
                        color: Colors.grey.shade300,
                        width: 1,
                      ),
                    ),
                    child: car.imageUrl != null
                        ? ClipRRect(
                            borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
                            child: Image.network(
                              car.imageUrl!,
                              fit: BoxFit.cover,
                              errorBuilder: (context, error, stackTrace) {
                                return _buildCarIcon();
                              },
                            ),
                          )
                        : _buildCarIcon(),
                  ),
                  const SizedBox(width: AppConstants.marginMedium),
                  
                  // Car basic info
                  Expanded(
                    child: Column(
                      crossAxisAlignment: CrossAxisAlignment.start,
                      children: [
                        Text(
                          car.fullName,
                          style: const TextStyle(
                            fontSize: AppConstants.fontSizeLarge,
                            fontWeight: FontWeight.bold,
                          ),
                          maxLines: 1,
                          overflow: TextOverflow.ellipsis,
                        ),
                        const SizedBox(height: 4),
                        Row(
                          children: [
                            Icon(
                              Icons.palette,
                              size: 16,
                              color: Colors.grey.shade600,
                            ),
                            const SizedBox(width: 4),
                            Text(
                              car.color,
                              style: TextStyle(
                                fontSize: AppConstants.fontSizeSmall,
                                color: Colors.grey.shade600,
                              ),
                            ),
                            const SizedBox(width: AppConstants.marginMedium),
                            Icon(
                              Icons.local_gas_station,
                              size: 16,
                              color: Colors.grey.shade600,
                            ),
                            const SizedBox(width: 4),
                            Text(
                              car.fuelType,
                              style: TextStyle(
                                fontSize: AppConstants.fontSizeSmall,
                                color: Colors.grey.shade600,
                              ),
                            ),
                          ],
                        ),
                        const SizedBox(height: 4),
                        Row(
                          children: [
                            Icon(
                              Icons.speed,
                              size: 16,
                              color: Colors.grey.shade600,
                            ),
                            const SizedBox(width: 4),
                            Text(
                              '${car.mileage.toStringAsFixed(0)} km',
                              style: TextStyle(
                                fontSize: AppConstants.fontSizeSmall,
                                color: Colors.grey.shade600,
                              ),
                            ),
                            const SizedBox(width: AppConstants.marginMedium),
                            Icon(
                              Icons.attach_money,
                              size: 16,
                              color: Colors.grey.shade600,
                            ),
                            Text(
                              car.priceString,
                              style: TextStyle(
                                fontSize: AppConstants.fontSizeSmall,
                                color: Colors.grey.shade600,
                                fontWeight: FontWeight.w600,
                              ),
                            ),
                          ],
                        ),
                      ],
                    ),
                  ),
                  
                  // Status indicators
                  Column(
                    children: [
                      _buildStatusIndicator(
                        car.isEngineOn,
                        Icons.power,
                        const Color(AppConstants.engineOnColor),
                        const Color(AppConstants.engineOffColor),
                      ),
                      const SizedBox(height: 8),
                      _buildStatusIndicator(
                        !car.isLocked,
                        Icons.lock_open,
                        const Color(AppConstants.unlockedColor),
                        const Color(AppConstants.lockedColor),
                      ),
                    ],
                  ),
                ],
              ),
              
              const SizedBox(height: AppConstants.marginMedium),
              
              // Status bars (fuel, battery, temperature)
              Row(
                children: [
                  Expanded(
                    child: _buildStatusBar(
                      'Fuel',
                      car.fuelLevel,
                      const Color(AppConstants.secondaryColor),
                      Icons.local_gas_station,
                    ),
                  ),
                  if (car.isElectric || car.isHybrid) ...[
                    const SizedBox(width: AppConstants.marginMedium),
                    Expanded(
                      child: _buildStatusBar(
                        'Battery',
                        car.batteryLevel,
                        const Color(AppConstants.engineOnColor),
                        Icons.battery_charging_full,
                      ),
                    ),
                  ],
                ],
              ),
              
              const SizedBox(height: AppConstants.marginMedium),
              
              // Current status
              Container(
                padding: const EdgeInsets.all(AppConstants.paddingSmall),
                decoration: BoxDecoration(
                  color: car.isEngineOn 
                      ? const Color(AppConstants.engineOnColor).withOpacity(0.1)
                      : Colors.grey.shade100,
                  borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
                ),
                child: Row(
                  children: [
                    Icon(
                      car.isEngineOn ? Icons.directions_car : Icons.local_parking,
                      size: 20,
                      color: car.isEngineOn 
                          ? const Color(AppConstants.engineOnColor)
                          : Colors.grey.shade600,
                    ),
                    const SizedBox(width: 8),
                    Text(
                      car.isEngineOn 
                          ? 'Running - ${car.speedString} - Gear ${car.currentGear}'
                          : 'Parked - ${car.isLocked ? 'Locked' : 'Unlocked'}',
                      style: TextStyle(
                        fontSize: AppConstants.fontSizeSmall,
                        color: car.isEngineOn 
                            ? const Color(AppConstants.engineOnColor)
                            : Colors.grey.shade600,
                        fontWeight: FontWeight.w500,
                      ),
                    ),
                    const Spacer(),
                    if (car.lightsOn)
                      const Icon(
                        Icons.lightbulb,
                        size: 16,
                        color: Color(AppConstants.lightsOnColor),
                      ),
                    if (car.airConditioningOn) ...[
                      const SizedBox(width: 4),
                      const Icon(
                        Icons.ac_unit,
                        size: 16,
                        color: Color(AppConstants.airConditioningOnColor),
                      ),
                    ],
                    if (car.alarmOn) ...[
                      const SizedBox(width: 4),
                      const Icon(
                        Icons.security,
                        size: 16,
                        color: Color(AppConstants.alarmOnColor),
                      ),
                    ],
                  ],
                ),
              ),
              
              // Action buttons
              if (showControls) ...[
                const SizedBox(height: AppConstants.marginMedium),
                Row(
                  children: [
                    if (onControlTap != null)
                      Expanded(
                        child: ElevatedButton.icon(
                          onPressed: onControlTap,
                          icon: const Icon(Icons.settings_remote, size: 18),
                          label: const Text('Control'),
                          style: ElevatedButton.styleFrom(
                            backgroundColor: const Color(AppConstants.primaryColor),
                            foregroundColor: Colors.white,
                            shape: RoundedRectangleBorder(
                              borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
                            ),
                            padding: const EdgeInsets.symmetric(vertical: 8),
                          ),
                        ),
                      ),
                    if (onEditTap != null) ...[
                      const SizedBox(width: AppConstants.marginSmall),
                      Expanded(
                        child: OutlinedButton.icon(
                          onPressed: onEditTap,
                          icon: const Icon(Icons.edit, size: 18),
                          label: const Text('Edit'),
                          style: OutlinedButton.styleFrom(
                            foregroundColor: const Color(AppConstants.primaryColor),
                            side: const BorderSide(
                              color: Color(AppConstants.primaryColor),
                            ),
                            shape: RoundedRectangleBorder(
                              borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
                            ),
                            padding: const EdgeInsets.symmetric(vertical: 8),
                          ),
                        ),
                      ),
                    ],
                    if (onDeleteTap != null) ...[
                      const SizedBox(width: AppConstants.marginSmall),
                      IconButton(
                        onPressed: onDeleteTap,
                        icon: const Icon(Icons.delete),
                        color: const Color(AppConstants.errorColor),
                        style: IconButton.styleFrom(
                          backgroundColor: const Color(AppConstants.errorColor).withOpacity(0.1),
                        ),
                      ),
                    ],
                  ],
                ),
              ],
            ],
          ),
        ),
      ),
    );
  }

  Widget _buildCarIcon() {
    return const Icon(
      Icons.directions_car,
      size: 32,
      color: Color(AppConstants.primaryColor),
    );
  }

  Widget _buildStatusIndicator(bool isActive, IconData icon, Color activeColor, Color inactiveColor) {
    return Container(
      padding: const EdgeInsets.all(6),
      decoration: BoxDecoration(
        color: isActive ? activeColor.withOpacity(0.1) : inactiveColor.withOpacity(0.1),
        shape: BoxShape.circle,
      ),
      child: Icon(
        icon,
        size: 16,
        color: isActive ? activeColor : inactiveColor,
      ),
    );
  }

  Widget _buildStatusBar(String label, double value, Color color, IconData icon) {
    return Column(
      crossAxisAlignment: CrossAxisAlignment.start,
      children: [
        Row(
          children: [
            Icon(icon, size: 16, color: Colors.grey.shade600),
            const SizedBox(width: 4),
            Text(
              label,
              style: TextStyle(
                fontSize: AppConstants.fontSizeSmall,
                color: Colors.grey.shade600,
                fontWeight: FontWeight.w500,
              ),
            ),
            const Spacer(),
            Text(
              '${value.toStringAsFixed(0)}%',
              style: TextStyle(
                fontSize: AppConstants.fontSizeSmall,
                color: Colors.grey.shade800,
                fontWeight: FontWeight.w600,
              ),
            ),
          ],
        ),
        const SizedBox(height: 4),
        LinearProgressIndicator(
          value: value / 100,
          backgroundColor: Colors.grey.shade300,
          valueColor: AlwaysStoppedAnimation<Color>(color),
          minHeight: 4,
        ),
      ],
    );
  }
}