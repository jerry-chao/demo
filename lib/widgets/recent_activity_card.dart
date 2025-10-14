import 'package:flutter/material.dart';
import '../utils/constants.dart';

class RecentActivityCard extends StatelessWidget {
  const RecentActivityCard({Key? key}) : super(key: key);

  @override
  Widget build(BuildContext context) {
    return Container(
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
          Row(
            children: [
              Icon(
                Icons.history,
                color: Colors.grey.shade600,
                size: 20,
              ),
              const SizedBox(width: AppConstants.marginSmall),
              Text(
                'Recent Activity',
                style: TextStyle(
                  fontSize: AppConstants.fontSizeMedium,
                  fontWeight: FontWeight.w600,
                  color: Colors.grey.shade800,
                ),
              ),
            ],
          ),
          const SizedBox(height: AppConstants.marginMedium),
          
          // Activity items
          _buildActivityItem(
            icon: Icons.power,
            title: 'Engine Started',
            subtitle: 'Toyota Camry',
            time: '2 minutes ago',
            color: const Color(AppConstants.engineOnColor),
          ),
          
          _buildActivityItem(
            icon: Icons.lock,
            title: 'Car Locked',
            subtitle: 'Honda Civic',
            time: '15 minutes ago',
            color: const Color(AppConstants.lockedColor),
          ),
          
          _buildActivityItem(
            icon: Icons.add_circle,
            title: 'Car Added',
            subtitle: 'Tesla Model 3',
            time: '1 hour ago',
            color: const Color(AppConstants.primaryColor),
          ),
          
          _buildActivityItem(
            icon: Icons.local_gas_station,
            title: 'Low Fuel Alert',
            subtitle: 'BMW X5',
            time: '2 hours ago',
            color: const Color(AppConstants.errorColor),
            isLast: true,
          ),
        ],
      ),
    );
  }

  Widget _buildActivityItem({
    required IconData icon,
    required String title,
    required String subtitle,
    required String time,
    required Color color,
    bool isLast = false,
  }) {
    return Column(
      children: [
        Row(
          children: [
            // Icon container
            Container(
              padding: const EdgeInsets.all(8),
              decoration: BoxDecoration(
                color: color.withOpacity(0.1),
                shape: BoxShape.circle,
              ),
              child: Icon(
                icon,
                color: color,
                size: 16,
              ),
            ),
            
            const SizedBox(width: AppConstants.marginMedium),
            
            // Content
            Expanded(
              child: Column(
                crossAxisAlignment: CrossAxisAlignment.start,
                children: [
                  Text(
                    title,
                    style: const TextStyle(
                      fontSize: AppConstants.fontSizeMedium,
                      fontWeight: FontWeight.w600,
                    ),
                  ),
                  const SizedBox(height: 2),
                  Text(
                    subtitle,
                    style: TextStyle(
                      fontSize: AppConstants.fontSizeSmall,
                      color: Colors.grey.shade600,
                    ),
                  ),
                ],
              ),
            ),
            
            // Time
            Text(
              time,
              style: TextStyle(
                fontSize: AppConstants.fontSizeSmall,
                color: Colors.grey.shade500,
              ),
            ),
          ],
        ),
        
        if (!isLast) ...[
          const SizedBox(height: AppConstants.marginMedium),
          Divider(
            color: Colors.grey.shade200,
            height: 1,
            indent: 48,
          ),
          const SizedBox(height: AppConstants.marginMedium),
        ],
      ],
    );
  }
}